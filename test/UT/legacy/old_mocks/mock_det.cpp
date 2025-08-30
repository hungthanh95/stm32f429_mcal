/**
 * Mock implementation for Development Error Tracer (Det) - Unit Test Support
 * Copyright (C) 2025 STM32F4 Implementation
 */

#include "mock_det.h"
#include <string.h>

/* ================================ [ MOCK DATA ] =============================================== */
MockDetState mock_det_state = {0};

/* ================================ [ MOCK FUNCTIONS ] ========================================== */

/**
 * @brief Reset mock Det state
 */
void mock_det_reset(void)
{
    memset(&mock_det_state, 0, sizeof(MockDetState));
}

/**
 * @brief Mock Det_ReportError function
 */
Std_ReturnType Det_ReportError(uint16_t ModuleId, uint8_t InstanceId, uint8_t ApiId, uint8_t ErrorId)
{
    mock_det_state.det_report_error_call_count++;
    
    /* Store last error */
    mock_det_state.last_error.ModuleId = ModuleId;
    mock_det_state.last_error.InstanceId = InstanceId;
    mock_det_state.last_error.ApiId = ApiId;
    mock_det_state.last_error.ErrorId = ErrorId;
    
    /* Store in history (circular buffer) */
    if (mock_det_state.error_history_count < 10) {
        mock_det_state.error_history[mock_det_state.error_history_count] = mock_det_state.last_error;
        mock_det_state.error_history_count++;
    } else {
        /* Shift history and add new error */
        for (int i = 0; i < 9; i++) {
            mock_det_state.error_history[i] = mock_det_state.error_history[i + 1];
        }
        mock_det_state.error_history[9] = mock_det_state.last_error;
    }
    
    return E_OK;
}

/**
 * @brief Get error count for specific error ID
 */
int mock_det_get_error_count(uint8_t ErrorId)
{
    int count = 0;
    int max_check = (mock_det_state.error_history_count < 10) ? mock_det_state.error_history_count : 10;
    
    for (int i = 0; i < max_check; i++) {
        if (mock_det_state.error_history[i].ErrorId == ErrorId) {
            count++;
        }
    }
    
    return count;
}

/**
 * @brief Check if specific error was reported
 */
bool mock_det_was_error_reported(uint16_t ModuleId, uint8_t ApiId, uint8_t ErrorId)
{
    int max_check = (mock_det_state.error_history_count < 10) ? mock_det_state.error_history_count : 10;
    
    for (int i = 0; i < max_check; i++) {
        if (mock_det_state.error_history[i].ModuleId == ModuleId &&
            mock_det_state.error_history[i].ApiId == ApiId &&
            mock_det_state.error_history[i].ErrorId == ErrorId) {
            return true;
        }
    }
    
    return false;
}
