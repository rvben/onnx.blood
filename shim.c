/*
 * A small bridge to ONNX Runtime that loads the library at run time.
 *
 * Only the functions used here are declared, taken from onnxruntime_c_api.h (MIT license, Copyright (c)
 * Microsoft Corporation). The C API is a table of function pointers that only ever grows at its end, so
 * the positions below hold for every release that has the requested API version. check_api.c compares
 * them and the signatures with an installed header.
 *
 * Every function that can fail writes a NUL-terminated message into err and returns a failure value.
 */
#define _POSIX_C_SOURCE 200809L
#include <dlfcn.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "api.h"

#define MAX_RANK 8
#define MAX_OUTPUTS 64
#define MAX_PATH_BYTES 4096

enum { BACKEND_AUTO = 0, BACKEND_CPU = 1, BACKEND_COREML = 2 };

/* The loaded library. It stays loaded for the life of the process. */
static pthread_mutex_t load_lock = PTHREAD_MUTEX_INITIALIZER;
static void *library;
static char library_path[MAX_PATH_BYTES];
static void *const *api;
static OrtEnv *env;

#define FN(name) ((name##_fn)api[I_##name])

static void say(char *err, size_t cap, const char *text) {
    if (cap > 0) snprintf(err, cap, "%s", text);
}

/* Moves the message of a failed call into err. Returns 1 when the call had failed. */
static int failed(OrtStatus *status, char *err, size_t cap) {
    if (status == NULL) return 0;
    say(err, cap, FN(GetErrorMessage)(status));
    FN(ReleaseStatus)(status);
    return 1;
}

/* Copies len bytes into a NUL-terminated buffer of MAX_PATH_BYTES; 0 when they are no path. */
static int as_path(char *out, const uint8_t *bytes, size_t len) {
    if (len >= MAX_PATH_BYTES || (len > 0 && memchr(bytes, 0, len) != NULL)) return 0;
    if (len > 0) memcpy(out, bytes, len);
    out[len] = 0;
    return 1;
}

static int try_load(const char *path, char *err, size_t cap) {
    void *handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (handle == NULL) {
        const char *why = dlerror();
        say(err, cap, why != NULL ? why : "the library did not load");
        return 0;
    }
    OrtGetApiBase_fn get_base = (OrtGetApiBase_fn)dlsym(handle, "OrtGetApiBase");
    const OrtApiBase *base = get_base != NULL ? get_base() : NULL;
    if (base == NULL) {
        if (cap > 0) snprintf(err, cap, "%s is not ONNX Runtime", path);
        dlclose(handle);
        return 0;
    }
    void *const *table = (void *const *)base->GetApi(API_VERSION);
    if (table == NULL) {
        if (cap > 0) snprintf(err, cap, "ONNX Runtime %s is too old, API %d is needed", base->GetVersionString(), API_VERSION);
        dlclose(handle);
        return 0;
    }
    api = table;
    OrtEnv *created = NULL;
    if (failed(FN(CreateEnv)(ORT_LOG_ERROR, "onnx.blood", &created), err, cap)) {
        api = NULL;
        dlclose(handle);
        return 0;
    }
    failed(FN(DisableTelemetryEvents)(created), err, cap);
    env = created;
    library = handle;
    snprintf(library_path, sizeof library_path, "%s", path);
    return 1;
}

/* Loads the library once. An explicit path is the only candidate when it is given. */
static int load(const char *explicit_path, char *err, size_t cap) {
    static const char *const candidates[] = {
#ifdef __APPLE__
        "/opt/homebrew/lib/libonnxruntime.dylib", "/usr/local/lib/libonnxruntime.dylib", "libonnxruntime.dylib",
#else
        "libonnxruntime.so.1", "libonnxruntime.so", "/usr/local/lib/libonnxruntime.so.1",
#endif
    };
    int ok = 0;
    pthread_mutex_lock(&load_lock);
    if (library != NULL) {
        ok = explicit_path[0] == 0 || strcmp(explicit_path, library_path) == 0;
        if (!ok && cap > 0) snprintf(err, cap, "ONNX Runtime is already loaded from %s", library_path);
    } else if (explicit_path[0] != 0) {
        ok = try_load(explicit_path, err, cap);
    } else {
        char first[256];
        first[0] = 0;
        for (size_t i = 0; !ok && i < sizeof candidates / sizeof candidates[0]; i++) {
            char why[256];
            why[0] = 0;
            ok = try_load(candidates[i], why, sizeof why);
            if (!ok && first[0] == 0) snprintf(first, sizeof first, "%s", why);
        }
        if (!ok && cap > 0) snprintf(err, cap, "ONNX Runtime was not found: %s", first);
    }
    pthread_mutex_unlock(&load_lock);
    return ok;
}

typedef struct {
    char *name;
    int rank;
    int64_t dims[MAX_RANK];
} Port;

typedef struct {
    OrtSession *session;
    OrtMemoryInfo *memory;
    size_t outputs;
    Port input;
    Port output[MAX_OUTPUTS];      /* shapes as the model declares them, -1 where open */
    Port result[MAX_OUTPUTS];      /* shapes of the last run; name unused */
    const char *names[MAX_OUTPUTS];
    OrtValue *values[MAX_OUTPUTS]; /* the results of the last run */
    size_t counts[MAX_OUTPUTS];
    int backend;
} Model;

static void drop_results(Model *m) {
    for (size_t i = 0; i < m->outputs; i++) {
        if (m->values[i] != NULL) FN(ReleaseValue)(m->values[i]);
        m->values[i] = NULL;
        m->counts[i] = 0;
        m->result[i].rank = 0;
    }
}

void blood_onnx_close(uint64_t handle) {
    Model *m = (Model *)(uintptr_t)handle;
    if (m == NULL) return;
    drop_results(m);
    if (m->session != NULL) FN(ReleaseSession)(m->session);
    if (m->memory != NULL) FN(ReleaseMemoryInfo)(m->memory);
    free(m->input.name);
    for (size_t i = 0; i < m->outputs; i++) free(m->output[i].name);
    free(m);
}

/* Reads the shape of an input or output and checks that it is a tensor of floats. */
static int describe(const OrtTypeInfo *type, Port *port, char *err, size_t cap) {
    const OrtTensorTypeAndShapeInfo *tensor = NULL;
    if (failed(FN(CastTypeInfoToTensorInfo)(type, &tensor), err, cap)) return 0;
    if (tensor == NULL) {
        say(err, cap, "the model has an input or output that is not a tensor");
        return 0;
    }
    int element = 0;
    size_t rank = 0;
    if (failed(FN(GetTensorElementType)(tensor, &element), err, cap)) return 0;
    if (element != ORT_ELEMENT_FLOAT) {
        say(err, cap, "the model has an input or output that is not 32-bit floating point");
        return 0;
    }
    if (failed(FN(GetDimensionsCount)(tensor, &rank), err, cap)) return 0;
    if (rank > MAX_RANK) {
        say(err, cap, "the model has a tensor of more than 8 dimensions");
        return 0;
    }
    port->rank = (int)rank;
    return !failed(FN(GetDimensions)(tensor, port->dims, rank), err, cap);
}

static int port_of(Model *m, int is_input, size_t index, Port *port, char *err, size_t cap) {
    OrtAllocator *allocator = NULL;
    if (failed(FN(GetAllocatorWithDefaultOptions)(&allocator), err, cap)) return 0;
    char *name = NULL;
    OrtStatus *status = is_input ? FN(SessionGetInputName)(m->session, index, allocator, &name)
                                 : FN(SessionGetOutputName)(m->session, index, allocator, &name);
    if (failed(status, err, cap)) return 0;
    port->name = strdup(name);
    failed(FN(AllocatorFree)(allocator, name), err, cap);
    if (port->name == NULL) {
        say(err, cap, "out of memory");
        return 0;
    }
    OrtTypeInfo *type = NULL;
    status = is_input ? FN(SessionGetInputTypeInfo)(m->session, index, &type)
                      : FN(SessionGetOutputTypeInfo)(m->session, index, &type);
    if (failed(status, err, cap)) return 0;
    int ok = describe(type, port, err, cap);
    FN(ReleaseTypeInfo)(type);
    return ok;
}

static int create_session(Model *m, const char *path, int backend, int threads, char *err, size_t cap) {
    OrtSessionOptions *options = NULL;
    if (failed(FN(CreateSessionOptions)(&options), err, cap)) return 0;
    int ok = !failed(FN(SetSessionLogSeverityLevel)(options, ORT_LOG_ERROR), err, cap)
        && !failed(FN(SetSessionGraphOptimizationLevel)(options, ORT_OPTIMIZE_ALL), err, cap)
        && !failed(FN(SetIntraOpNumThreads)(options, threads), err, cap)
        && !failed(FN(SetInterOpNumThreads)(options, 1), err, cap)
        /* Waiting threads that spin take time from the decoders and the other cameras. */
        && !failed(FN(AddSessionConfigEntry)(options, "session.intra_op.allow_spinning", "0"), err, cap);
    if (ok && backend == BACKEND_COREML) {
        CoreML_fn coreml = (CoreML_fn)dlsym(library, "OrtSessionOptionsAppendExecutionProvider_CoreML");
        if (coreml == NULL) {
            say(err, cap, "this ONNX Runtime has no CoreML support");
            ok = 0;
        } else {
            ok = !failed(coreml(options, COREML_ML_PROGRAM), err, cap);
        }
    }
    ok = ok && !failed(FN(CreateSession)(env, path, options, &m->session), err, cap);
    FN(ReleaseSessionOptions)(options);
    if (ok) m->backend = backend;
    return ok;
}

uint64_t blood_onnx_open(const uint8_t *model, size_t model_len, const uint8_t *lib, size_t lib_len,
                           int32_t backend, int32_t threads, uint8_t *err_bytes, size_t cap) {
    char *err = (char *)err_bytes;
    char path[MAX_PATH_BYTES], explicit_path[MAX_PATH_BYTES];
    if (!as_path(path, model, model_len) || model_len == 0) {
        say(err, cap, "the model path is empty, too long or contains a NUL byte");
        return 0;
    }
    if (!as_path(explicit_path, lib, lib_len)) {
        say(err, cap, "the library path is too long or contains a NUL byte");
        return 0;
    }
    if (!load(explicit_path, err, cap)) return 0;
    Model *m = calloc(1, sizeof *m);
    if (m == NULL) {
        say(err, cap, "out of memory");
        return 0;
    }
    if (threads < 0) threads = 0;
    if (threads > 64) threads = 64;

    int ok;
    if (backend == BACKEND_AUTO) {
        /* CoreML where it works, the processor otherwise. */
#ifdef __APPLE__
        ok = create_session(m, path, BACKEND_COREML, threads, err, cap)
          || create_session(m, path, BACKEND_CPU, threads, err, cap);
#else
        ok = create_session(m, path, BACKEND_CPU, threads, err, cap);
#endif
    } else {
        ok = create_session(m, path, backend == BACKEND_COREML ? BACKEND_COREML : BACKEND_CPU, threads, err, cap);
    }

    size_t inputs = 0, outputs = 0;
    ok = ok && !failed(FN(SessionGetInputCount)(m->session, &inputs), err, cap)
            && !failed(FN(SessionGetOutputCount)(m->session, &outputs), err, cap);
    if (ok && (inputs != 1 || outputs == 0 || outputs > MAX_OUTPUTS)) {
        say(err, cap, "the model needs exactly one input and between 1 and 64 outputs");
        ok = 0;
    }
    if (ok) {
        m->outputs = outputs;
        ok = port_of(m, 1, 0, &m->input, err, cap);
        for (size_t i = 0; ok && i < outputs; i++) {
            ok = port_of(m, 0, i, &m->output[i], err, cap);
            m->names[i] = m->output[i].name;
        }
    }
    ok = ok && !failed(FN(CreateCpuMemoryInfo)(ORT_ARENA_ALLOCATOR, ORT_MEM_DEFAULT, &m->memory), err, cap);
    if (!ok) {
        blood_onnx_close((uint64_t)(uintptr_t)m);
        return 0;
    }
    return (uint64_t)(uintptr_t)m;
}

int32_t blood_onnx_backend(uint64_t handle) {
    return ((Model *)(uintptr_t)handle)->backend;
}

int32_t blood_onnx_outputs(uint64_t handle) {
    return (int32_t)((Model *)(uintptr_t)handle)->outputs;
}

/* The port of a model: which is 0 for the input, 1 for a declared output, 2 for a result. */
static const Port *port_at(const Model *m, int32_t which, uint32_t index) {
    if (which == 0) return index == 0 ? &m->input : NULL;
    if (index >= m->outputs) return NULL;
    return which == 1 ? &m->output[index] : &m->result[index];
}

/* Writes the name and returns its length, which may exceed cap; -1 for no such port. */
int32_t blood_onnx_name(uint64_t handle, int32_t which, uint32_t index, uint8_t *out, size_t cap) {
    const Port *port = port_at((const Model *)(uintptr_t)handle, which, index);
    if (port == NULL || port->name == NULL) return -1;
    size_t len = strlen(port->name);
    size_t copied = len < cap ? len : cap;
    if (copied > 0) memcpy(out, port->name, copied);
    return len > INT32_MAX ? -1 : (int32_t)len;
}

/* Writes the dimensions and returns the rank; -1 for no such port. */
int32_t blood_onnx_shape(uint64_t handle, int32_t which, uint32_t index, int64_t *dims, size_t cap) {
    const Port *port = port_at((const Model *)(uintptr_t)handle, which, index);
    if (port == NULL || (size_t)port->rank > cap) return -1;
    for (int i = 0; i < port->rank; i++) dims[i] = port->dims[i];
    return port->rank;
}

/* Runs the model on data, which is only borrowed for the duration of the call. */
int32_t blood_onnx_run(uint64_t handle, const float *data, size_t len, const int64_t *dims, size_t rank,
                         uint8_t *err_bytes, size_t cap) {
    char *err = (char *)err_bytes;
    Model *m = (Model *)(uintptr_t)handle;
    drop_results(m);
    if (rank != (size_t)m->input.rank) {
        if (cap > 0) snprintf(err, cap, "the model input has %d dimensions, got %zu", m->input.rank, rank);
        return 0;
    }
    size_t count = 1;
    for (size_t i = 0; i < rank; i++) {
        if (dims[i] <= 0 || (m->input.dims[i] >= 0 && dims[i] != m->input.dims[i])) {
            if (cap > 0) snprintf(err, cap, "dimension %zu of the input is %lld, the model wants %lld", i, (long long)dims[i], (long long)m->input.dims[i]);
            return 0;
        }
        if ((uint64_t)dims[i] > (SIZE_MAX / sizeof(float)) / count) {
            say(err, cap, "the input shape is too large");
            return 0;
        }
        count *= (size_t)dims[i];
    }
    if (count != len) {
        if (cap > 0) snprintf(err, cap, "the input shape holds %zu values, got %zu", count, len);
        return 0;
    }
    OrtValue *input = NULL;
    /* The runtime reads the input and does not write it. */
    if (failed(FN(CreateTensorWithDataAsOrtValue)(m->memory, (void *)data, len * sizeof(float), dims, rank,
                                                  ORT_ELEMENT_FLOAT, &input), err, cap)) return 0;
    const char *input_name = m->input.name;
    const OrtValue *inputs[1] = {input};
    int ok = !failed(FN(Run)(m->session, NULL, &input_name, inputs, 1, m->names, m->outputs, m->values), err, cap);
    FN(ReleaseValue)(input);

    for (size_t i = 0; ok && i < m->outputs; i++) {
        OrtTensorTypeAndShapeInfo *info = NULL;
        ok = !failed(FN(GetTensorTypeAndShape)(m->values[i], &info), err, cap);
        if (!ok) break;
        int element = 0;
        size_t out_rank = 0;
        ok = !failed(FN(GetTensorElementType)(info, &element), err, cap)
            && !failed(FN(GetDimensionsCount)(info, &out_rank), err, cap)
            && !failed(FN(GetTensorShapeElementCount)(info, &m->counts[i]), err, cap);
        if (ok && (element != ORT_ELEMENT_FLOAT || out_rank > MAX_RANK)) {
            say(err, cap, "the model returned an output of an unexpected type");
            ok = 0;
        }
        ok = ok && !failed(FN(GetDimensions)(info, m->result[i].dims, out_rank), err, cap);
        if (ok) m->result[i].rank = (int)out_rank;
        FN(ReleaseTensorTypeAndShapeInfo)(info);
    }
    if (!ok) drop_results(m);
    return ok;
}

/* The number of values of a result of the last run; -1 when there is none. */
int64_t blood_onnx_count(uint64_t handle, uint32_t index) {
    const Model *m = (const Model *)(uintptr_t)handle;
    if (index >= m->outputs || m->values[index] == NULL || m->counts[index] > INT64_MAX / 8) return -1;
    return (int64_t)m->counts[index];
}

/* Copies a result of the last run into out, which must have exactly its size. */
int32_t blood_onnx_copy(uint64_t handle, uint32_t index, float *out, size_t len) {
    Model *m = (Model *)(uintptr_t)handle;
    if (index >= m->outputs || m->values[index] == NULL || m->counts[index] != len) return 0;
    void *data = NULL;
    char err[1];
    if (failed(FN(GetTensorMutableData)(m->values[index], &data), err, sizeof err)) return 0;
    if (len > 0) memcpy(out, data, len * sizeof(float));
    return 1;
}
