/*
 * Not part of the build. Checks api.h against an installed header:
 *   clang -std=c11 -fsyntax-only -Werror -I/opt/homebrew/opt/onnxruntime/include/onnxruntime check_api.c
 */
#include <stddef.h>
#include "onnxruntime_c_api.h"
#include "coreml_provider_factory.h"
#define BLOOD_ONNX_CHECK_API
#include "api.h"

_Static_assert(offsetof(OrtApi, GetErrorMessage) == I_GetErrorMessage * sizeof(void *), "position of GetErrorMessage");
_Static_assert(offsetof(OrtApi, CreateEnv) == I_CreateEnv * sizeof(void *), "position of CreateEnv");
_Static_assert(offsetof(OrtApi, DisableTelemetryEvents) == I_DisableTelemetryEvents * sizeof(void *), "position of DisableTelemetryEvents");
_Static_assert(offsetof(OrtApi, CreateSession) == I_CreateSession * sizeof(void *), "position of CreateSession");
_Static_assert(offsetof(OrtApi, Run) == I_Run * sizeof(void *), "position of Run");
_Static_assert(offsetof(OrtApi, CreateSessionOptions) == I_CreateSessionOptions * sizeof(void *), "position of CreateSessionOptions");
_Static_assert(offsetof(OrtApi, SetSessionGraphOptimizationLevel) == I_SetSessionGraphOptimizationLevel * sizeof(void *), "position of SetSessionGraphOptimizationLevel");
_Static_assert(offsetof(OrtApi, SetIntraOpNumThreads) == I_SetIntraOpNumThreads * sizeof(void *), "position of SetIntraOpNumThreads");
_Static_assert(offsetof(OrtApi, SetInterOpNumThreads) == I_SetInterOpNumThreads * sizeof(void *), "position of SetInterOpNumThreads");
_Static_assert(offsetof(OrtApi, AddSessionConfigEntry) == I_AddSessionConfigEntry * sizeof(void *), "position of AddSessionConfigEntry");
_Static_assert(offsetof(OrtApi, SetSessionLogSeverityLevel) == I_SetSessionLogSeverityLevel * sizeof(void *), "position of SetSessionLogSeverityLevel");
_Static_assert(offsetof(OrtApi, SessionGetInputCount) == I_SessionGetInputCount * sizeof(void *), "position of SessionGetInputCount");
_Static_assert(offsetof(OrtApi, SessionGetOutputCount) == I_SessionGetOutputCount * sizeof(void *), "position of SessionGetOutputCount");
_Static_assert(offsetof(OrtApi, SessionGetInputName) == I_SessionGetInputName * sizeof(void *), "position of SessionGetInputName");
_Static_assert(offsetof(OrtApi, SessionGetOutputName) == I_SessionGetOutputName * sizeof(void *), "position of SessionGetOutputName");
_Static_assert(offsetof(OrtApi, SessionGetInputTypeInfo) == I_SessionGetInputTypeInfo * sizeof(void *), "position of SessionGetInputTypeInfo");
_Static_assert(offsetof(OrtApi, SessionGetOutputTypeInfo) == I_SessionGetOutputTypeInfo * sizeof(void *), "position of SessionGetOutputTypeInfo");
_Static_assert(offsetof(OrtApi, CastTypeInfoToTensorInfo) == I_CastTypeInfoToTensorInfo * sizeof(void *), "position of CastTypeInfoToTensorInfo");
_Static_assert(offsetof(OrtApi, GetTensorElementType) == I_GetTensorElementType * sizeof(void *), "position of GetTensorElementType");
_Static_assert(offsetof(OrtApi, GetDimensionsCount) == I_GetDimensionsCount * sizeof(void *), "position of GetDimensionsCount");
_Static_assert(offsetof(OrtApi, GetDimensions) == I_GetDimensions * sizeof(void *), "position of GetDimensions");
_Static_assert(offsetof(OrtApi, GetTensorShapeElementCount) == I_GetTensorShapeElementCount * sizeof(void *), "position of GetTensorShapeElementCount");
_Static_assert(offsetof(OrtApi, CreateCpuMemoryInfo) == I_CreateCpuMemoryInfo * sizeof(void *), "position of CreateCpuMemoryInfo");
_Static_assert(offsetof(OrtApi, CreateTensorWithDataAsOrtValue) == I_CreateTensorWithDataAsOrtValue * sizeof(void *), "position of CreateTensorWithDataAsOrtValue");
_Static_assert(offsetof(OrtApi, GetTensorMutableData) == I_GetTensorMutableData * sizeof(void *), "position of GetTensorMutableData");
_Static_assert(offsetof(OrtApi, GetTensorTypeAndShape) == I_GetTensorTypeAndShape * sizeof(void *), "position of GetTensorTypeAndShape");
_Static_assert(offsetof(OrtApi, GetAllocatorWithDefaultOptions) == I_GetAllocatorWithDefaultOptions * sizeof(void *), "position of GetAllocatorWithDefaultOptions");
_Static_assert(offsetof(OrtApi, AllocatorFree) == I_AllocatorFree * sizeof(void *), "position of AllocatorFree");
_Static_assert(offsetof(OrtApi, ReleaseStatus) == I_ReleaseStatus * sizeof(void *), "position of ReleaseStatus");
_Static_assert(offsetof(OrtApi, ReleaseMemoryInfo) == I_ReleaseMemoryInfo * sizeof(void *), "position of ReleaseMemoryInfo");
_Static_assert(offsetof(OrtApi, ReleaseSession) == I_ReleaseSession * sizeof(void *), "position of ReleaseSession");
_Static_assert(offsetof(OrtApi, ReleaseValue) == I_ReleaseValue * sizeof(void *), "position of ReleaseValue");
_Static_assert(offsetof(OrtApi, ReleaseTypeInfo) == I_ReleaseTypeInfo * sizeof(void *), "position of ReleaseTypeInfo");
_Static_assert(offsetof(OrtApi, ReleaseTensorTypeAndShapeInfo) == I_ReleaseTensorTypeAndShapeInfo * sizeof(void *), "position of ReleaseTensorTypeAndShapeInfo");
_Static_assert(offsetof(OrtApi, ReleaseSessionOptions) == I_ReleaseSessionOptions * sizeof(void *), "position of ReleaseSessionOptions");

void check_signatures(const OrtApi *api);
void check_signatures(const OrtApi *api) {
    GetErrorMessage_fn p_GetErrorMessage = (GetErrorMessage_fn)0; __typeof__(api->GetErrorMessage) q_GetErrorMessage = p_GetErrorMessage; (void)q_GetErrorMessage;
    CreateEnv_fn p_CreateEnv = (CreateEnv_fn)0; __typeof__(api->CreateEnv) q_CreateEnv = p_CreateEnv; (void)q_CreateEnv;
    DisableTelemetryEvents_fn p_DisableTelemetryEvents = (DisableTelemetryEvents_fn)0; __typeof__(api->DisableTelemetryEvents) q_DisableTelemetryEvents = p_DisableTelemetryEvents; (void)q_DisableTelemetryEvents;
    CreateSession_fn p_CreateSession = (CreateSession_fn)0; __typeof__(api->CreateSession) q_CreateSession = p_CreateSession; (void)q_CreateSession;
    Run_fn p_Run = (Run_fn)0; __typeof__(api->Run) q_Run = p_Run; (void)q_Run;
    CreateSessionOptions_fn p_CreateSessionOptions = (CreateSessionOptions_fn)0; __typeof__(api->CreateSessionOptions) q_CreateSessionOptions = p_CreateSessionOptions; (void)q_CreateSessionOptions;
    SetSessionGraphOptimizationLevel_fn p_SetSessionGraphOptimizationLevel = (SetSessionGraphOptimizationLevel_fn)0; __typeof__(api->SetSessionGraphOptimizationLevel) q_SetSessionGraphOptimizationLevel = p_SetSessionGraphOptimizationLevel; (void)q_SetSessionGraphOptimizationLevel;
    SetIntraOpNumThreads_fn p_SetIntraOpNumThreads = (SetIntraOpNumThreads_fn)0; __typeof__(api->SetIntraOpNumThreads) q_SetIntraOpNumThreads = p_SetIntraOpNumThreads; (void)q_SetIntraOpNumThreads;
    SetInterOpNumThreads_fn p_SetInterOpNumThreads = (SetInterOpNumThreads_fn)0; __typeof__(api->SetInterOpNumThreads) q_SetInterOpNumThreads = p_SetInterOpNumThreads; (void)q_SetInterOpNumThreads;
    AddSessionConfigEntry_fn p_AddSessionConfigEntry = (AddSessionConfigEntry_fn)0; __typeof__(api->AddSessionConfigEntry) q_AddSessionConfigEntry = p_AddSessionConfigEntry; (void)q_AddSessionConfigEntry;
    SetSessionLogSeverityLevel_fn p_SetSessionLogSeverityLevel = (SetSessionLogSeverityLevel_fn)0; __typeof__(api->SetSessionLogSeverityLevel) q_SetSessionLogSeverityLevel = p_SetSessionLogSeverityLevel; (void)q_SetSessionLogSeverityLevel;
    SessionGetInputCount_fn p_SessionGetInputCount = (SessionGetInputCount_fn)0; __typeof__(api->SessionGetInputCount) q_SessionGetInputCount = p_SessionGetInputCount; (void)q_SessionGetInputCount;
    SessionGetOutputCount_fn p_SessionGetOutputCount = (SessionGetOutputCount_fn)0; __typeof__(api->SessionGetOutputCount) q_SessionGetOutputCount = p_SessionGetOutputCount; (void)q_SessionGetOutputCount;
    SessionGetInputName_fn p_SessionGetInputName = (SessionGetInputName_fn)0; __typeof__(api->SessionGetInputName) q_SessionGetInputName = p_SessionGetInputName; (void)q_SessionGetInputName;
    SessionGetOutputName_fn p_SessionGetOutputName = (SessionGetOutputName_fn)0; __typeof__(api->SessionGetOutputName) q_SessionGetOutputName = p_SessionGetOutputName; (void)q_SessionGetOutputName;
    SessionGetInputTypeInfo_fn p_SessionGetInputTypeInfo = (SessionGetInputTypeInfo_fn)0; __typeof__(api->SessionGetInputTypeInfo) q_SessionGetInputTypeInfo = p_SessionGetInputTypeInfo; (void)q_SessionGetInputTypeInfo;
    SessionGetOutputTypeInfo_fn p_SessionGetOutputTypeInfo = (SessionGetOutputTypeInfo_fn)0; __typeof__(api->SessionGetOutputTypeInfo) q_SessionGetOutputTypeInfo = p_SessionGetOutputTypeInfo; (void)q_SessionGetOutputTypeInfo;
    CastTypeInfoToTensorInfo_fn p_CastTypeInfoToTensorInfo = (CastTypeInfoToTensorInfo_fn)0; __typeof__(api->CastTypeInfoToTensorInfo) q_CastTypeInfoToTensorInfo = p_CastTypeInfoToTensorInfo; (void)q_CastTypeInfoToTensorInfo;
    GetTensorElementType_fn p_GetTensorElementType = (GetTensorElementType_fn)0; __typeof__(api->GetTensorElementType) q_GetTensorElementType = p_GetTensorElementType; (void)q_GetTensorElementType;
    GetDimensionsCount_fn p_GetDimensionsCount = (GetDimensionsCount_fn)0; __typeof__(api->GetDimensionsCount) q_GetDimensionsCount = p_GetDimensionsCount; (void)q_GetDimensionsCount;
    GetDimensions_fn p_GetDimensions = (GetDimensions_fn)0; __typeof__(api->GetDimensions) q_GetDimensions = p_GetDimensions; (void)q_GetDimensions;
    GetTensorShapeElementCount_fn p_GetTensorShapeElementCount = (GetTensorShapeElementCount_fn)0; __typeof__(api->GetTensorShapeElementCount) q_GetTensorShapeElementCount = p_GetTensorShapeElementCount; (void)q_GetTensorShapeElementCount;
    CreateCpuMemoryInfo_fn p_CreateCpuMemoryInfo = (CreateCpuMemoryInfo_fn)0; __typeof__(api->CreateCpuMemoryInfo) q_CreateCpuMemoryInfo = p_CreateCpuMemoryInfo; (void)q_CreateCpuMemoryInfo;
    CreateTensorWithDataAsOrtValue_fn p_CreateTensorWithDataAsOrtValue = (CreateTensorWithDataAsOrtValue_fn)0; __typeof__(api->CreateTensorWithDataAsOrtValue) q_CreateTensorWithDataAsOrtValue = p_CreateTensorWithDataAsOrtValue; (void)q_CreateTensorWithDataAsOrtValue;
    GetTensorMutableData_fn p_GetTensorMutableData = (GetTensorMutableData_fn)0; __typeof__(api->GetTensorMutableData) q_GetTensorMutableData = p_GetTensorMutableData; (void)q_GetTensorMutableData;
    GetTensorTypeAndShape_fn p_GetTensorTypeAndShape = (GetTensorTypeAndShape_fn)0; __typeof__(api->GetTensorTypeAndShape) q_GetTensorTypeAndShape = p_GetTensorTypeAndShape; (void)q_GetTensorTypeAndShape;
    GetAllocatorWithDefaultOptions_fn p_GetAllocatorWithDefaultOptions = (GetAllocatorWithDefaultOptions_fn)0; __typeof__(api->GetAllocatorWithDefaultOptions) q_GetAllocatorWithDefaultOptions = p_GetAllocatorWithDefaultOptions; (void)q_GetAllocatorWithDefaultOptions;
    AllocatorFree_fn p_AllocatorFree = (AllocatorFree_fn)0; __typeof__(api->AllocatorFree) q_AllocatorFree = p_AllocatorFree; (void)q_AllocatorFree;
    ReleaseStatus_fn p_ReleaseStatus = (ReleaseStatus_fn)0; __typeof__(api->ReleaseStatus) q_ReleaseStatus = p_ReleaseStatus; (void)q_ReleaseStatus;
    ReleaseMemoryInfo_fn p_ReleaseMemoryInfo = (ReleaseMemoryInfo_fn)0; __typeof__(api->ReleaseMemoryInfo) q_ReleaseMemoryInfo = p_ReleaseMemoryInfo; (void)q_ReleaseMemoryInfo;
    ReleaseSession_fn p_ReleaseSession = (ReleaseSession_fn)0; __typeof__(api->ReleaseSession) q_ReleaseSession = p_ReleaseSession; (void)q_ReleaseSession;
    ReleaseValue_fn p_ReleaseValue = (ReleaseValue_fn)0; __typeof__(api->ReleaseValue) q_ReleaseValue = p_ReleaseValue; (void)q_ReleaseValue;
    ReleaseTypeInfo_fn p_ReleaseTypeInfo = (ReleaseTypeInfo_fn)0; __typeof__(api->ReleaseTypeInfo) q_ReleaseTypeInfo = p_ReleaseTypeInfo; (void)q_ReleaseTypeInfo;
    ReleaseTensorTypeAndShapeInfo_fn p_ReleaseTensorTypeAndShapeInfo = (ReleaseTensorTypeAndShapeInfo_fn)0; __typeof__(api->ReleaseTensorTypeAndShapeInfo) q_ReleaseTensorTypeAndShapeInfo = p_ReleaseTensorTypeAndShapeInfo; (void)q_ReleaseTensorTypeAndShapeInfo;
    ReleaseSessionOptions_fn p_ReleaseSessionOptions = (ReleaseSessionOptions_fn)0; __typeof__(api->ReleaseSessionOptions) q_ReleaseSessionOptions = p_ReleaseSessionOptions; (void)q_ReleaseSessionOptions;
}

_Static_assert(ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT == ORT_ELEMENT_FLOAT, "float");
_Static_assert(ORT_LOGGING_LEVEL_ERROR == ORT_LOG_ERROR, "log level");
_Static_assert(ORT_ENABLE_ALL == ORT_OPTIMIZE_ALL, "optimization");
_Static_assert(OrtArenaAllocator == ORT_ARENA_ALLOCATOR, "allocator");
_Static_assert(OrtMemTypeDefault == ORT_MEM_DEFAULT, "memory type");
_Static_assert(COREML_FLAG_CREATE_MLPROGRAM == COREML_ML_PROGRAM, "CoreML model format");
