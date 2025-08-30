/**
 * STM32F4 AUTOSAR MCAL - PORT Driver Integration Test Utilities
 * Copyright (C) 2025 STM32F4 Implementation
 * 
 * Utility functions for PORT Driver Integration Tests
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include "port_it_utils.h"
#include "port_it_config.h"
#include "Port.h"
#include "stm32f4_hal.h"
#include <stdio.h>
#include <string.h>

/* ================================ [ MACROS    ] ============================================== */

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */

/* ================================ [ DATAS     ] ============================================== */
static IT_Port_TestResult_t currentTestResult = {0};
static IT_Port_TestConfig_t currentTestConfig = {0};
static uint32_t testStartTime = 0;

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Initialize test utilities
 */
void IT_Port_Utils_Init(void)
{
    /* Initialize test result structure */
    memset(&currentTestResult, 0, sizeof(currentTestResult));
    
    /* Set default test configuration */
    currentTestConfig.enabledCategories = 0xFF;  /* All categories */
    currentTestConfig.verboseOutput = TRUE;
    currentTestConfig.hardwareLoopback = FALSE;
    currentTestConfig.manualVerification = FALSE;
    currentTestConfig.maxExecutionTimeMs = IT_PORT_MAX_TEST_DURATION_MS;
    
    testStartTime = HAL_GetTick();
}

/**
 * @brief Start a test case
 */
void IT_Port_Utils_StartTest(const char* testName)
{
    if (currentTestConfig.verboseOutput) {
        printf("\n[TEST START] %s\n", testName);
    }
    currentTestResult.totalTests++;
}

/**
 * @brief Mark test as passed
 */
void IT_Port_Utils_TestPass(const char* testName, const char* message)
{
    currentTestResult.passedTests++;
    
    if (currentTestConfig.verboseOutput) {
        printf("[PASS] %s: %s\n", testName, message ? message : "OK");
    }
}

/**
 * @brief Mark test as failed
 */
void IT_Port_Utils_TestFail(const char* testName, const char* message)
{
    currentTestResult.failedTests++;
    
    printf("[FAIL] %s: %s\n", testName, message ? message : "Unknown error");
}

/**
 * @brief Mark test as skipped
 */
void IT_Port_Utils_TestSkip(const char* testName, const char* reason)
{
    currentTestResult.skippedTests++;
    
    if (currentTestConfig.verboseOutput) {
        printf("[SKIP] %s: %s\n", testName, reason ? reason : "Skipped");
    }
}

/**
 * @brief Check if test should be skipped based on configuration
 */
boolean IT_Port_Utils_ShouldSkipTest(uint8_t testCategory)
{
    return ((currentTestConfig.enabledCategories & testCategory) == 0);
}

/**
 * @brief Get current test results
 */
IT_Port_TestResult_t IT_Port_Utils_GetResults(void)
{
    currentTestResult.executionTimeMs = HAL_GetTick() - testStartTime;
    return currentTestResult;
}

/**
 * @brief Print test summary
 */
void IT_Port_Utils_PrintSummary(void)
{
    IT_Port_TestResult_t result = IT_Port_Utils_GetResults();
    
    printf("\n");
    printf("=====================================\n");
    printf("    PORT INTEGRATION TEST SUMMARY    \n");
    printf("=====================================\n");
    printf("Total Tests:     %lu\n", result.totalTests);
    printf("Passed:          %lu\n", result.passedTests);
    printf("Failed:          %lu\n", result.failedTests);
    printf("Skipped:         %lu\n", result.skippedTests);
    printf("Execution Time:  %lu ms\n", result.executionTimeMs);
    printf("Success Rate:    %.1f%%\n", 
           result.totalTests > 0 ? 
           (float)(result.passedTests * 100) / result.totalTests : 0.0f);
    printf("=====================================\n");
    
    if (result.failedTests == 0) {
        printf("✓ ALL TESTS PASSED!\n");
    } else {
        printf("✗ %lu TESTS FAILED!\n", result.failedTests);
    }
}

/**
 * @brief Delay function with timeout check
 */
boolean IT_Port_Utils_DelayWithTimeout(uint32_t delayMs)
{
    uint32_t startTime = HAL_GetTick();
    uint32_t currentTime;
    
    do {
        HAL_Delay(1);
        currentTime = HAL_GetTick();
        
        /* Check for timeout */
        if ((currentTime - testStartTime) > currentTestConfig.maxExecutionTimeMs) {
            return FALSE;  /* Timeout occurred */
        }
        
    } while ((currentTime - startTime) < delayMs);
    
    return TRUE;  /* Delay completed successfully */
}

/**
 * @brief Read pin state with error handling
 */
boolean IT_Port_Utils_ReadPin(Port_PinType pin, boolean* state)
{
    if (state == NULL) {
        return FALSE;
    }
    
    Port_PortIdType portId = PORT_GET_PORT_ID(pin);
    Port_PinIdType pinId = PORT_GET_PIN_ID(pin);
    
    GPIO_TypeDef* gpioBase = NULL;
    
    switch (portId) {
        case PORT_A: gpioBase = GPIOA; break;
        case PORT_B: gpioBase = GPIOB; break;
        case PORT_C: gpioBase = GPIOC; break;
        case PORT_D: gpioBase = GPIOD; break;
        case PORT_E: gpioBase = GPIOE; break;
        case PORT_F: gpioBase = GPIOF; break;
        case PORT_G: gpioBase = GPIOG; break;
        case PORT_H_ID: gpioBase = GPIOH; break;
        case PORT_I_ID: gpioBase = GPIOI; break;
        default: return FALSE;
    }
    
    *state = (HAL_GPIO_ReadPin(gpioBase, (1U << pinId)) == GPIO_PIN_SET);
    return TRUE;
}

/**
 * @brief Write pin state with error handling
 */
boolean IT_Port_Utils_WritePin(Port_PinType pin, boolean state)
{
    Port_PortIdType portId = PORT_GET_PORT_ID(pin);
    Port_PinIdType pinId = PORT_GET_PIN_ID(pin);
    
    GPIO_TypeDef* gpioBase = NULL;
    
    switch (portId) {
        case PORT_A: gpioBase = GPIOA; break;
        case PORT_B: gpioBase = GPIOB; break;
        case PORT_C: gpioBase = GPIOC; break;
        case PORT_D: gpioBase = GPIOD; break;
        case PORT_E: gpioBase = GPIOE; break;
        case PORT_F: gpioBase = GPIOF; break;
        case PORT_G: gpioBase = GPIOG; break;
        case PORT_H_ID: gpioBase = GPIOH; break;
        case PORT_I_ID: gpioBase = GPIOI; break;
        default: return FALSE;
    }
    
    HAL_GPIO_WritePin(gpioBase, (1U << pinId), state ? GPIO_PIN_SET : GPIO_PIN_RESET);
    return TRUE;
}

/**
 * @brief Toggle pin state
 */
boolean IT_Port_Utils_TogglePin(Port_PinType pin)
{
    boolean currentState;
    
    if (!IT_Port_Utils_ReadPin(pin, &currentState)) {
        return FALSE;
    }
    
    return IT_Port_Utils_WritePin(pin, !currentState);
}

/**
 * @brief Generate pin blink pattern
 */
boolean IT_Port_Utils_BlinkPin(Port_PinType pin, uint32_t count, uint32_t onTimeMs, uint32_t offTimeMs)
{
    for (uint32_t i = 0; i < count; i++) {
        /* Turn on */
        if (!IT_Port_Utils_WritePin(pin, TRUE)) {
            return FALSE;
        }
        
        if (!IT_Port_Utils_DelayWithTimeout(onTimeMs)) {
            return FALSE;  /* Timeout */
        }
        
        /* Turn off */
        if (!IT_Port_Utils_WritePin(pin, FALSE)) {
            return FALSE;
        }
        
        if (i < count - 1) {  /* Don't delay after last blink */
            if (!IT_Port_Utils_DelayWithTimeout(offTimeMs)) {
                return FALSE;  /* Timeout */
            }
        }
    }
    
    return TRUE;
}

/**
 * @brief Wait for button press with timeout
 */
boolean IT_Port_Utils_WaitForButtonPress(Port_PinType buttonPin, uint32_t timeoutMs)
{
    uint32_t startTime = HAL_GetTick();
    boolean buttonState, lastButtonState = FALSE;
    
    /* Read initial state */
    if (!IT_Port_Utils_ReadPin(buttonPin, &lastButtonState)) {
        return FALSE;
    }
    
    while ((HAL_GetTick() - startTime) < timeoutMs) {
        if (!IT_Port_Utils_ReadPin(buttonPin, &buttonState)) {
            return FALSE;
        }
        
        /* Detect button press (transition from low to high) */
        if (buttonState && !lastButtonState) {
            /* Debounce */
            IT_Port_Utils_DelayWithTimeout(IT_PORT_BUTTON_DEBOUNCE_MS);
            
            /* Verify button is still pressed */
            if (IT_Port_Utils_ReadPin(buttonPin, &buttonState) && buttonState) {
                return TRUE;  /* Button press detected */
            }
        }
        
        lastButtonState = buttonState;
        HAL_Delay(10);  /* Small delay to avoid excessive polling */
    }
    
    return FALSE;  /* Timeout without button press */
}

/**
 * @brief Verify hardware connectivity
 */
boolean IT_Port_Utils_VerifyHardware(void)
{
    /* Test basic LED functionality */
    if (!IT_Port_Utils_WritePin(IT_PORT_LED_GREEN, TRUE)) {
        printf("ERROR: Cannot control Green LED\n");
        return FALSE;
    }
    
    IT_Port_Utils_DelayWithTimeout(100);
    
    if (!IT_Port_Utils_WritePin(IT_PORT_LED_GREEN, FALSE)) {
        printf("ERROR: Cannot turn off Green LED\n");
        return FALSE;
    }
    
    /* Test Red LED */
    if (!IT_Port_Utils_WritePin(IT_PORT_LED_RED, TRUE)) {
        printf("ERROR: Cannot control Red LED\n");
        return FALSE;
    }
    
    IT_Port_Utils_DelayWithTimeout(100);
    
    if (!IT_Port_Utils_WritePin(IT_PORT_LED_RED, FALSE)) {
        printf("ERROR: Cannot turn off Red LED\n");
        return FALSE;
    }
    
    printf("Hardware verification: OK\n");
    return TRUE;
}

/**
 * @brief Set test configuration
 */
void IT_Port_Utils_SetConfig(const IT_Port_TestConfig_t* config)
{
    if (config != NULL) {
        currentTestConfig = *config;
    }
}

/**
 * @brief Get current test configuration
 */
IT_Port_TestConfig_t IT_Port_Utils_GetConfig(void)
{
    return currentTestConfig;
}

/**
 * @brief Reset test statistics
 */
void IT_Port_Utils_Reset(void)
{
    memset(&currentTestResult, 0, sizeof(currentTestResult));
    testStartTime = HAL_GetTick();
}
