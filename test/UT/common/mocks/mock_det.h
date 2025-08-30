/**
 * Mock header for Development Error Tracer (Det) - Unit Test Support
 * Copyright (C) 2025 STM32F4 Implementation
 */
#ifndef MOCK_DET_H
#define MOCK_DET_H

#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ================================ [ MOCK TYPES ] ============================================== */
typedef struct {
    uint16_t ModuleId;
    uint8_t InstanceId;
    uint8_t ApiId;
    uint8_t ErrorId;
} DetErrorRecord;

typedef struct {
    int det_report_error_call_count;
    DetErrorRecord last_error;
    DetErrorRecord error_history[10];  /* Store last 10 errors */
    int error_history_count;
} MockDetState;

/* ================================ [ MOCK DATA ] =============================================== */
extern MockDetState mock_det_state;

/* ================================ [ MOCK FUNCTIONS ] ========================================== */
/**
 * @brief Reset mock Det state
 */
void mock_det_reset(void);

/**
 * @brief Mock Det_ReportError function
 */
Std_ReturnType Det_ReportError(uint16_t ModuleId, uint8_t InstanceId, uint8_t ApiId, uint8_t ErrorId);

/**
 * @brief Get error count for specific error ID
 */
int mock_det_get_error_count(uint8_t ErrorId);

/**
 * @brief Check if specific error was reported
 */
bool mock_det_was_error_reported(uint16_t ModuleId, uint8_t ApiId, uint8_t ErrorId);

#ifdef __cplusplus
}
#endif

#endif /* MOCK_DET_H */
