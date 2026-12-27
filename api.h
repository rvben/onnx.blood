/* The part of the ONNX Runtime C API that shim.c uses; see its first comment. */
#ifndef BLOOD_ONNX_ORT_API_H
#define BLOOD_ONNX_ORT_API_H
#include <stddef.h>
#include <stdint.h>

#define API_VERSION 16
#define ORT_LOG_ERROR 3
#define ORT_OPTIMIZE_ALL 99
#define ORT_ELEMENT_FLOAT 1
#define ORT_ARENA_ALLOCATOR 1
#define ORT_MEM_DEFAULT 0

/* COREML_FLAG_CREATE_MLPROGRAM of coreml_provider_factory.h. CoreML then calculates in 32 bits and gives what the
   processor gives. In the older format, which is the default, it rounds to 16 bits: box edges move by some pixels. */
enum { COREML_ML_PROGRAM = 0x010 };

#ifndef BLOOD_ONNX_CHECK_API
typedef struct OrtEnv OrtEnv;
typedef struct OrtStatus OrtStatus;
typedef struct OrtSession OrtSession;
typedef struct OrtSessionOptions OrtSessionOptions;
typedef struct OrtRunOptions OrtRunOptions;
typedef struct OrtValue OrtValue;
typedef struct OrtTypeInfo OrtTypeInfo;
typedef struct OrtTensorTypeAndShapeInfo OrtTensorTypeAndShapeInfo;
typedef struct OrtMemoryInfo OrtMemoryInfo;
typedef struct OrtAllocator OrtAllocator;
/* Enumerations of the header, which have the size of an int. */
typedef int OrtLoggingLevel;
typedef int GraphOptimizationLevel;
typedef int ONNXTensorElementDataType;
typedef struct {
    const void *(*GetApi)(uint32_t version);
    const char *(*GetVersionString)(void);
} OrtApiBase;
#endif

typedef const OrtApiBase *(*OrtGetApiBase_fn)(void);
typedef OrtStatus *(*CoreML_fn)(OrtSessionOptions *options, uint32_t flags);

typedef const char *(*GetErrorMessage_fn)(const OrtStatus *status);
typedef OrtStatus *(*CreateEnv_fn)(OrtLoggingLevel level, const char *log_id, OrtEnv **out);
typedef OrtStatus *(*DisableTelemetryEvents_fn)(const OrtEnv *env);
typedef OrtStatus *(*CreateSession_fn)(const OrtEnv *env, const char *path, const OrtSessionOptions *options, OrtSession **out);
typedef OrtStatus *(*Run_fn)(OrtSession *session, const OrtRunOptions *run, const char *const *input_names, const OrtValue *const *inputs, size_t input_count, const char *const *output_names, size_t output_count, OrtValue **outputs);
typedef OrtStatus *(*CreateSessionOptions_fn)(OrtSessionOptions **out);
typedef OrtStatus *(*SetSessionGraphOptimizationLevel_fn)(OrtSessionOptions *options, GraphOptimizationLevel level);
typedef OrtStatus *(*SetIntraOpNumThreads_fn)(OrtSessionOptions *options, int threads);
typedef OrtStatus *(*SetInterOpNumThreads_fn)(OrtSessionOptions *options, int threads);
typedef OrtStatus *(*AddSessionConfigEntry_fn)(OrtSessionOptions *options, const char *key, const char *value);
typedef OrtStatus *(*SetSessionLogSeverityLevel_fn)(OrtSessionOptions *options, int level);
typedef OrtStatus *(*SessionGetInputCount_fn)(const OrtSession *session, size_t *out);
typedef OrtStatus *(*SessionGetOutputCount_fn)(const OrtSession *session, size_t *out);
typedef OrtStatus *(*SessionGetInputName_fn)(const OrtSession *session, size_t index, OrtAllocator *allocator, char **out);
typedef OrtStatus *(*SessionGetOutputName_fn)(const OrtSession *session, size_t index, OrtAllocator *allocator, char **out);
typedef OrtStatus *(*SessionGetInputTypeInfo_fn)(const OrtSession *session, size_t index, OrtTypeInfo **out);
typedef OrtStatus *(*SessionGetOutputTypeInfo_fn)(const OrtSession *session, size_t index, OrtTypeInfo **out);
typedef OrtStatus *(*CastTypeInfoToTensorInfo_fn)(const OrtTypeInfo *type, const OrtTensorTypeAndShapeInfo **out);
typedef OrtStatus *(*GetTensorElementType_fn)(const OrtTensorTypeAndShapeInfo *info, ONNXTensorElementDataType *out);
typedef OrtStatus *(*GetDimensionsCount_fn)(const OrtTensorTypeAndShapeInfo *info, size_t *out);
typedef OrtStatus *(*GetDimensions_fn)(const OrtTensorTypeAndShapeInfo *info, int64_t *values, size_t count);
typedef OrtStatus *(*GetTensorShapeElementCount_fn)(const OrtTensorTypeAndShapeInfo *info, size_t *out);
typedef OrtStatus *(*CreateCpuMemoryInfo_fn)(int allocator_type, int mem_type, OrtMemoryInfo **out);
typedef OrtStatus *(*CreateTensorWithDataAsOrtValue_fn)(const OrtMemoryInfo *memory, void *data, size_t bytes, const int64_t *shape, size_t rank, ONNXTensorElementDataType type, OrtValue **out);
typedef OrtStatus *(*GetTensorMutableData_fn)(OrtValue *value, void **out);
typedef OrtStatus *(*GetTensorTypeAndShape_fn)(const OrtValue *value, OrtTensorTypeAndShapeInfo **out);
typedef OrtStatus *(*GetAllocatorWithDefaultOptions_fn)(OrtAllocator **out);
typedef OrtStatus *(*AllocatorFree_fn)(OrtAllocator *allocator, void *p);
typedef void (*ReleaseStatus_fn)(OrtStatus *p);
typedef void (*ReleaseMemoryInfo_fn)(OrtMemoryInfo *p);
typedef void (*ReleaseSession_fn)(OrtSession *p);
typedef void (*ReleaseValue_fn)(OrtValue *p);
typedef void (*ReleaseTypeInfo_fn)(OrtTypeInfo *p);
typedef void (*ReleaseTensorTypeAndShapeInfo_fn)(OrtTensorTypeAndShapeInfo *p);
typedef void (*ReleaseSessionOptions_fn)(OrtSessionOptions *p);

/* Positions in the table that GetApi returns. */
enum {
    I_GetErrorMessage = 2,
    I_CreateEnv = 3,
    I_DisableTelemetryEvents = 6,
    I_CreateSession = 7,
    I_Run = 9,
    I_CreateSessionOptions = 10,
    I_SetSessionGraphOptimizationLevel = 23,
    I_SetIntraOpNumThreads = 24,
    I_SetInterOpNumThreads = 25,
    I_AddSessionConfigEntry = 130,
    I_SetSessionLogSeverityLevel = 22,
    I_SessionGetInputCount = 30,
    I_SessionGetOutputCount = 31,
    I_SessionGetInputName = 36,
    I_SessionGetOutputName = 37,
    I_SessionGetInputTypeInfo = 33,
    I_SessionGetOutputTypeInfo = 34,
    I_CastTypeInfoToTensorInfo = 55,
    I_GetTensorElementType = 60,
    I_GetDimensionsCount = 61,
    I_GetDimensions = 62,
    I_GetTensorShapeElementCount = 64,
    I_CreateCpuMemoryInfo = 69,
    I_CreateTensorWithDataAsOrtValue = 49,
    I_GetTensorMutableData = 51,
    I_GetTensorTypeAndShape = 65,
    I_GetAllocatorWithDefaultOptions = 78,
    I_AllocatorFree = 76,
    I_ReleaseStatus = 93,
    I_ReleaseMemoryInfo = 94,
    I_ReleaseSession = 95,
    I_ReleaseValue = 96,
    I_ReleaseTypeInfo = 98,
    I_ReleaseTensorTypeAndShapeInfo = 99,
    I_ReleaseSessionOptions = 100,
};
#endif
