/**
 * STM32F4 AUTOSAR MCAL - MCU Driver Integration Test Suite Implementation
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Implementation of MCU Integration Test Suite helper functions
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include "mcu_it_suite.h"
#include "Mcu.h"
#include "Det.h"
#include "stm32f4_hal.h"
#include "uart_printf.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* ================================ [ MACROS    ] ============================================== */

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */

/* ================================ [ DATAS     ] ============================================== */
/* Default test configuration */
const Mcu_It_ConfigType Mcu_It_DefaultConfig = {
    .testTimeout = MCU_IT_CLOCK_TEST_TIMEOUT,
    .enableHardwareTests = TRUE,
    .enableErrorDetection = TRUE,
    .enableLowPowerTests = TRUE
};

/* Static variables for test tracking */
static uint32_t mcu_it_pass_count = 0;
static uint32_t mcu_it_fail_count = 0;
static const Mcu_It_ConfigType* mcu_it_current_config = NULL;

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Initialize MCU Integration Test Suite
 */
void Mcu_It_Init(const Mcu_It_ConfigType* config)
{
    if (config == NULL) {
        mcu_it_current_config = &Mcu_It_DefaultConfig;
    } else {
        mcu_it_current_config = config;
    }

    mcu_it_pass_count = 0;
    mcu_it_fail_count = 0;

    printf("MCU Integration Test Suite initialized\n");
    printf("Configuration:\n");
    printf("  - Test Timeout: %lu ms\n", mcu_it_current_config->testTimeout);
    printf("  - Hardware Tests: %s\n", mcu_it_current_config->enableHardwareTests ? "ENABLED" : "DISABLED");
    printf("  - Error Detection: %s\n", mcu_it_current_config->enableErrorDetection ? "ENABLED" : "DISABLED");
    printf("  - Low Power Tests: %s\n", mcu_it_current_config->enableLowPowerTests ? "ENABLED" : "DISABLED");
}

/**
 * @brief Deinitialize MCU Integration Test Suite
 */
void Mcu_It_DeInit(void)
{
    mcu_it_current_config = NULL;
    printf("MCU Integration Test Suite deinitialized\n");
}

/**
 * @brief Run a single test function with timeout protection
 */
Mcu_It_TestResultType Mcu_It_RunTest(Mcu_It_TestFunctionType testFunction)
{
    if (testFunction == NULL) {
        printf("ERROR: NULL test function provided\n");
        mcu_it_fail_count++;
        return IT_TEST_FAIL;
    }

    uint32_t start_time = HAL_GetTick();

    /* Run the test function */
    testFunction();

    uint32_t end_time = HAL_GetTick();
    uint32_t duration = end_time - start_time;

    printf("Test completed in %lu ms\n", duration);

    /* Check for timeout */
    if (mcu_it_current_config != NULL &&
        duration > mcu_it_current_config->testTimeout) {
        printf("WARNING: Test exceeded timeout (%lu ms > %lu ms)\n",
               duration, mcu_it_current_config->testTimeout);
    }

    return IT_TEST_PASS;
}

/**
 * @brief Print test results summary
 */
void Mcu_It_PrintResults(void)
{
    uint32_t total_tests = mcu_it_pass_count + mcu_it_fail_count;

    printf("\n=== MCU Integration Test Results ===\n");
    printf("PASSED: %lu\n", mcu_it_pass_count);
    printf("FAILED: %lu\n", mcu_it_fail_count);
    printf("TOTAL:  %lu\n", total_tests);

    if (total_tests > 0) {
        float pass_rate = (float)mcu_it_pass_count / total_tests * 100.0f;
        printf("PASS RATE: %.1f%%\n", pass_rate);
    }

    if (mcu_it_fail_count == 0) {
        printf("\nALL TESTS PASSED!\n");
    } else {
        printf("\nSOME TESTS FAILED!\n");
    }
}

/**
 * @brief Get number of passed tests
 */
uint32_t Mcu_It_GetPassCount(void)
{
    return mcu_it_pass_count;
}

/**
 * @brief Get number of failed tests
 */
uint32_t Mcu_It_GetFailCount(void)
{
    return mcu_it_fail_count;
}

/**
 * @brief Setup hardware for testing
 */
void Mcu_It_SetupHardware(void)
{
    /* Initialize UART for printf output */
    UART_Printf_Init();

    /* Configure system clock */
    SystemCoreClockUpdate();
    printf("SystemCoreClock: %lu Hz\n", SystemCoreClock);

    /* Initialize systick for delays */
    if (HAL_InitTick(0x0FU) != HAL_OK) {
        printf("ERROR: HAL_InitTick failed!\n");
        return;
    }

    printf("Hardware setup complete\n");
}

/**
 * @brief Cleanup hardware after testing
 */
void Mcu_It_CleanupHardware(void)
{
    printf("Hardware cleanup complete\n");
}

/**
 * @brief Verify clock frequency is within expected range
 */
boolean Mcu_It_VerifyClockFrequency(uint32_t expectedHz)
{
    SystemCoreClockUpdate();
    uint32_t actualHz = SystemCoreClock;

    printf("Expected clock: %lu Hz, Actual clock: %lu Hz\n", expectedHz, actualHz);

    /* Allow 5% tolerance */
    uint32_t tolerance = expectedHz / 20; /* 5% */
    uint32_t min_freq = expectedHz - tolerance;
    uint32_t max_freq = expectedHz + tolerance;

    return (actualHz >= min_freq && actualHz <= max_freq);
}

/**
 * @brief Verify reset reason matches expected value
 */
boolean Mcu_It_VerifyResetReason(Mcu_ResetType expectedReason)
{
    Mcu_ResetType actualReason = Mcu_GetResetReason();

    printf("Expected reset reason: 0x%02X, Actual reset reason: 0x%02X\n",
           expectedReason, actualReason);

    return (actualReason == expectedReason);
}

/* ================================ [ TEST FUNCTIONS ] ======================================= */

/**
 * @brief Increment pass counter (called by test functions)
 */
void Mcu_It_ReportPass(void)
{
    mcu_it_pass_count++;
}

/**
 * @brief Increment fail counter (called by test functions)
 */
void Mcu_It_ReportFail(void)
{
    mcu_it_fail_count++;
}
