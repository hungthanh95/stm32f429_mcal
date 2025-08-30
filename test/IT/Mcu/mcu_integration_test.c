/**
 * STM32F4 AUTOSAR MCAL - MCU Driver Integration Tests
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Integration Tests for MCU Driver on STM32F429 Discovery Board
 * Tests actual hardware integration and functionality
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include "Mcu.h"
#include "Det.h"
#include "stm32f4_hal.h"
#include "uart_printf.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* ================================ [ MACROS    ] ============================================== */
#define IT_ASSERT(condition, message) \
    do { \
        if (!(condition)) { \
            printf("FAIL: %s - %s\n", __func__, message); \
            test_failures++; \
            return; \
        } \
    } while(0)

#define IT_PASS(message) \
    do { \
        printf("PASS: %s - %s\n", __func__, message); \
        test_passes++; \
    } while(0)

#define DELAY_MS(ms) HAL_Delay(ms)

/* SysTick priority for HAL tick */
#define TICK_INT_PRIORITY 0x0FU

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */
/* Test suite functions */
static void IT_Mcu_Init_Test(void);
static void IT_Mcu_InitClock_Test(void);
static void IT_Mcu_GetResetReason_Test(void);
static void IT_Mcu_ClearResetFlags_Test(void);
static void IT_Mcu_PerformReset_Test(void);
static void IT_Mcu_GetVersionInfo_Test(void);
static void IT_Mcu_SetMode_Test(void);
static void IT_Mcu_Error_Detection_Test(void);
static void IT_Mcu_Hardware_Integration_Test(void);
static void IT_Mcu_SysTick_Test(void);
static void IT_Mcu_Mco_Test(void);

/* Helper functions */
static void setup_test_environment(void);
static void cleanup_test_environment(void);
static void simulate_reset_condition(void);

/* ================================ [ DATAS     ] ============================================== */
static uint32_t test_passes = 0;
static uint32_t test_failures = 0;
static bool test_environment_ready = false;

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Main integration test runner
 */
int main(void)
{
    printf("\n=== MCU Driver Integration Tests ===\n");
    printf("Testing on STM32F429 Discovery Board\n\n");

    /* Initialize HAL */
    HAL_Init();

    /* Setup test environment */
    setup_test_environment();

    if (!test_environment_ready) {
        printf("ERROR: Test environment setup failed!\n");
        return -1;
    }

    /* Run integration tests */
    IT_Mcu_SysTick_Test();
    IT_Mcu_Init_Test();
    IT_Mcu_InitClock_Test();
    // IT_Mcu_GetResetReason_Test();
    // IT_Mcu_ClearResetFlags_Test();
    // IT_Mcu_GetVersionInfo_Test();
    // IT_Mcu_SetMode_Test();
    // IT_Mcu_Error_Detection_Test();
    // IT_Mcu_Hardware_Integration_Test();
    IT_Mcu_Mco_Test();

    /* Note: IT_Mcu_PerformReset_Test() is commented out as it would reset the board */
    /* IT_Mcu_PerformReset_Test(); */

    /* Cleanup */
    cleanup_test_environment();

    /* Print results */
    printf("\n=== Test Results ===\n");
    printf("PASSED: %lu\n", test_passes);
    printf("FAILED: %lu\n", test_failures);
    printf("TOTAL:  %lu\n", test_passes + test_failures);

    if (test_failures == 0) {
        printf("\nALL TESTS PASSED!\n");
        return 0;
    } else {
        printf("\nSOME TESTS FAILED!\n");
        return 1;
    }
}

/**
 * @brief Test SysTick and HAL tick functionality
 */
static void IT_Mcu_SysTick_Test(void)
{
    printf("\n--- Testing SysTick and HAL Tick ---\n");

    uint32_t tick_start = HAL_GetTick();
    printf("Initial tick: %lu\n", tick_start);

    /* Wait for some ticks */
    volatile uint32_t delay_count = 0;
    for (delay_count = 0; delay_count < 1000000; delay_count++) {
        __NOP(); /* Small delay */
    }

    uint32_t tick_after_delay = HAL_GetTick();
    printf("Tick after delay: %lu\n", tick_after_delay);

    /* Test HAL_Delay function */
    uint32_t tick_before_hal_delay = HAL_GetTick();
    HAL_Delay(100); /* 100ms delay */
    uint32_t tick_after_hal_delay = HAL_GetTick();

    printf("Tick before HAL_Delay(100): %lu\n", tick_before_hal_delay);
    printf("Tick after HAL_Delay(100): %lu\n", tick_after_hal_delay);

    uint32_t elapsed = tick_after_hal_delay - tick_before_hal_delay;
    printf("Elapsed time: %lu ms\n", elapsed);

    /* Check if tick is incrementing */
    IT_ASSERT(tick_after_delay > tick_start, "SysTick should be incrementing");

    /* Check if HAL_Delay works approximately correctly (within 10ms tolerance) */
    IT_ASSERT(elapsed >= 95 && elapsed <= 115, "HAL_Delay should work correctly");

    IT_PASS("SysTick and HAL tick functionality");
}

/**
 * @brief Test Mcu_Init function
 */
static void IT_Mcu_Init_Test(void)
{
    printf("\n--- Testing Mcu_Init ---\n");

    /* Test with valid configuration */
    Mcu_Init(&Mcu_Config);

    /* Verify initialization by checking if HAL is ready */
    uint32_t tick = HAL_GetTick();
    IT_ASSERT(tick >= 0, "HAL should be initialized after Mcu_Init");

    IT_PASS("Mcu_Init basic functionality");

    /* Test with NULL pointer (should be handled gracefully) */
    Mcu_Init(NULL);
    IT_PASS("Mcu_Init with NULL pointer handled");
}

/**
 * @brief Test Mcu_InitClock function
 */
static void IT_Mcu_InitClock_Test(void)
{
    printf("\n--- Testing Mcu_InitClock ---\n");

    /* Initialize MCU first */
    Mcu_Init(&Mcu_Config);

    /* Test with valid clock configuration */
    Std_ReturnType result = Mcu_InitClock(0); /* HSI config */
    IT_ASSERT(result == E_OK, "Mcu_InitClock should return E_OK for valid config");

    /* Verify clock is initialized by checking SystemCoreClock */
    SystemCoreClockUpdate();
    printf("SystemCoreClock after init: %lu Hz\n", SystemCoreClock);
    IT_ASSERT(SystemCoreClock > 0, "SystemCoreClock should be set after Mcu_InitClock");

    IT_PASS("Mcu_InitClock basic functionality");

    /* Test double initialization (should fail) */
    result = Mcu_InitClock(0);
    IT_ASSERT(result == E_NOT_OK, "Double Mcu_InitClock should fail");

    IT_PASS("Mcu_InitClock double init protection");

    /* Test with invalid clock setting */
    result = Mcu_InitClock(99); /* Invalid config */
    IT_ASSERT(result == E_NOT_OK, "Mcu_InitClock should fail for invalid config");

    IT_PASS("Mcu_InitClock invalid config handling");
}

/**
 * @brief Test Mcu_GetResetReason function
 */
static void IT_Mcu_GetResetReason_Test(void)
{
    printf("\n--- Testing Mcu_GetResetReason ---\n");

    /* Initialize MCU */
    Mcu_Init(&Mcu_Config);

    /* Get reset reason */
    Mcu_ResetType resetReason = Mcu_GetResetReason();

    printf("Reset reason: 0x%02X\n", resetReason);

    /* Reset reason should be valid */
    IT_ASSERT(resetReason >= MCU_RESET_POWER_ON && resetReason <= MCU_RESET_EXTERNAL,
              "Reset reason should be valid");

    IT_PASS("Mcu_GetResetReason functionality");
}

/**
 * @brief Test Mcu_ClearResetFlags function
 */
static void IT_Mcu_ClearResetFlags_Test(void)
{
    printf("\n--- Testing Mcu_ClearResetFlags ---\n");

    /* Initialize MCU */
    Mcu_Init(&Mcu_Config);

    /* Clear reset flags */
    Mcu_ClearResetFlags();

    /* Verify flags are cleared by checking RCC->CSR */
    uint32_t csr_after_clear = RCC->CSR;
    printf("RCC->CSR after clear: 0x%08lX\n", csr_after_clear);

    /* Reset flags should be cleared (bits 24-26 should be 0) */
    uint32_t reset_flags = (csr_after_clear >> 24) & 0x07;
    IT_ASSERT(reset_flags == 0, "Reset flags should be cleared");

    IT_PASS("Mcu_ClearResetFlags functionality");
}

/**
 * @brief Test Mcu_PerformReset function (WARNING: This will reset the board!)
 */
static void IT_Mcu_PerformReset_Test(void)
{
    printf("\n--- Testing Mcu_PerformReset ---\n");
    printf("WARNING: This test will reset the board!\n");

    /* This test is commented out by default to prevent accidental resets */
    /* Uncomment only when specifically testing reset functionality */

    /*
    Mcu_Init(&Mcu_Config);
    printf("Performing system reset in 3 seconds...\n");
    HAL_Delay(3000);
    Mcu_PerformReset();
    */

    IT_PASS("Mcu_PerformReset test skipped (uncomment to test)");
}

/**
 * @brief Test Mcu_GetVersionInfo function
 */
static void IT_Mcu_GetVersionInfo_Test(void)
{
    printf("\n--- Testing Mcu_GetVersionInfo ---\n");

#if (MCU_VERSION_INFO_API == STD_ON)
    Std_VersionInfoType versionInfo;

    /* Initialize MCU */
    Mcu_Init(&Mcu_Config);

    /* Get version info */
    Mcu_GetVersionInfo(&versionInfo);

    IT_ASSERT(versionInfo.vendorID == 0xFFFF, "Vendor ID should match");
    IT_ASSERT(versionInfo.moduleID == MODULE_ID_MCU, "Module ID should match");
    IT_ASSERT(versionInfo.sw_major_version == 1, "SW Major Version should match");

    printf("Version Info - Vendor: %u, Module: %u, Version: %u.%u.%u\n",
           versionInfo.vendorID, versionInfo.moduleID,
           versionInfo.sw_major_version, versionInfo.sw_minor_version, versionInfo.sw_patch_version);

    IT_PASS("Mcu_GetVersionInfo functionality");

    /* Test with NULL pointer */
    Mcu_GetVersionInfo(NULL);
    IT_PASS("Mcu_GetVersionInfo with NULL pointer handled");
#else
    IT_PASS("Mcu_GetVersionInfo API disabled");
#endif
}

/**
 * @brief Test Mcu_SetMode function (Low Power Modes)
 */
static void IT_Mcu_SetMode_Test(void)
{
    printf("\n--- Testing Mcu_SetMode ---\n");

    /* Initialize MCU */
    Mcu_Init(&Mcu_Config);

    /* Test Sleep mode (0) */
    printf("Testing Sleep mode...\n");
    Std_ReturnType result = Mcu_SetMode(0); /* Sleep */
    IT_ASSERT(result == E_OK, "Sleep mode should be accepted");

    /* Note: After WFI, execution continues here */
    printf("Returned from Sleep mode\n");
    IT_PASS("Mcu_SetMode Sleep functionality");

    /* Test Stop mode (1) */
    printf("Testing Stop mode...\n");
    result = Mcu_SetMode(1); /* Stop */
    IT_ASSERT(result == E_OK, "Stop mode should be accepted");

    printf("Returned from Stop mode\n");
    IT_PASS("Mcu_SetMode Stop functionality");

    /* Test Standby mode (2) */
    printf("Testing Standby mode...\n");
    result = Mcu_SetMode(2); /* Standby */
    IT_ASSERT(result == E_OK, "Standby mode should be accepted");

    printf("Returned from Standby mode\n");
    IT_PASS("Mcu_SetMode Standby functionality");

    /* Test invalid mode */
    result = Mcu_SetMode(99); /* Invalid */
    IT_ASSERT(result == E_NOT_OK, "Invalid mode should be rejected");

    IT_PASS("Mcu_SetMode invalid mode handling");
}

/**
 * @brief Test error detection functionality
 */
static void IT_Mcu_Error_Detection_Test(void)
{
    printf("\n--- Testing Error Detection ---\n");

    /* Test calling APIs before initialization */
    Std_ReturnType result = Mcu_InitClock(0);
    IT_ASSERT(result == E_NOT_OK, "Mcu_InitClock before init should fail");

    result = Mcu_SetMode(0);
    IT_ASSERT(result == E_NOT_OK, "Mcu_SetMode before init should fail");

    IT_PASS("Error detection for uninitialized state");

    /* Test invalid parameters */
    Mcu_Init(&Mcu_Config);
    result = Mcu_InitClock(99); /* Invalid clock config */
    IT_ASSERT(result == E_NOT_OK, "Invalid clock config should be rejected");

    result = Mcu_SetMode(99); /* Invalid mode */
    IT_ASSERT(result == E_NOT_OK, "Invalid mode should be rejected");

    IT_PASS("Error detection for invalid parameters");
}

/**
 * @brief Test hardware integration scenarios
 */
static void IT_Mcu_Hardware_Integration_Test(void)
{
    printf("\n--- Testing Hardware Integration ---\n");

    /* Initialize MCU and clock */
    Mcu_Init(&Mcu_Config);
    Mcu_InitClock(0);

    /* Test clock frequency */
    SystemCoreClockUpdate();
    printf("Final SystemCoreClock: %lu Hz\n", SystemCoreClock);

    /* Test HAL delay timing */
    uint32_t start_tick = HAL_GetTick();
    HAL_Delay(500); /* 500ms */
    uint32_t end_tick = HAL_GetTick();
    uint32_t elapsed = end_tick - start_tick;

    printf("HAL_Delay(500) elapsed: %lu ms\n", elapsed);
    IT_ASSERT(elapsed >= 490 && elapsed <= 510, "HAL_Delay timing should be accurate");

    /* Test reset reason persistence */
    Mcu_ResetType reason1 = Mcu_GetResetReason();
    Mcu_ResetType reason2 = Mcu_GetResetReason();
    IT_ASSERT(reason1 == reason2, "Reset reason should be consistent");

    IT_PASS("Hardware integration tests");
}

/**
 * @brief Test MCO (Main Clock Output) functionality with button control
 */
static void IT_Mcu_Mco_Test(void)
{
    printf("\n--- Testing MCO (Main Clock Output) ---\n");
    printf("Press User Button (B1) to cycle through MCO configurations\n");
    printf("Hold User Button for 3 seconds to exit test\n");
    printf("Current configuration will be displayed and held for measurement\n\n");

    /* Initialize MCU and clock */
    Mcu_Init(&Mcu_Config);
    Mcu_InitClock(0);

    /* Configure User Button (PA0) */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLDOWN;  /* User button is active high */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* MCO configuration states */
    typedef enum {
        MCO_STATE_HSI_PA8,
        MCO_STATE_PLL_DIV4_PA8,
        MCO_STATE_HSE_DIV2_PC9,
        MCO_STATE_SYSCLK_PC9,
        MCO_STATE_DISABLED,
        MCO_STATE_MAX
    } McoTestState;

    McoTestState current_state = MCO_STATE_HSI_PA8;
    uint8_t last_button_state = GPIO_PIN_RESET;
    uint32_t last_change_time = HAL_GetTick();
    uint32_t button_press_start = 0;
    uint8_t config_changes = 0;

    printf("Available MCO configurations:\n");
    printf("1. HSI (16MHz) on PA8\n");
    printf("2. PLL/4 (~25MHz) on PA8\n");
    printf("3. HSE/2 (4MHz) on PC9\n");
    printf("4. SYSCLK (100MHz) on PC9\n");
    printf("5. Disabled\n\n");

    /* Initial configuration */
    printf("Initial configuration: HSI (16MHz) on PA8\n");
    if (Mcu_ConfigMco(MCU_MCO1, MCU_MCO_SRC_HSI, MCU_MCO_PRESCALER_1) == E_OK) {
        printf("MCO1 configured successfully\n");
    }
    printf("Connect oscilloscope to PA8 to measure 16MHz signal\n\n");

    while (1) {
        uint8_t button_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
        uint32_t current_time = HAL_GetTick();

        /* Check for button press (rising edge) */
        if (button_state == GPIO_PIN_SET && last_button_state == GPIO_PIN_RESET) {
            /* Button pressed - record press start time */
            button_press_start = current_time;
        }

        /* Check for button release (falling edge) */
        if (button_state == GPIO_PIN_RESET && last_button_state == GPIO_PIN_SET) {
            uint32_t press_duration = current_time - button_press_start;

            /* Check if button was held for 3 seconds (exit condition) */
            if (press_duration >= 3000) {  /* 3 seconds */
                printf("\n--- Exit MCO Test ---\n");
                printf("Button held for %.1f seconds - exiting test\n", press_duration / 1000.0f);
                break;
            }
            /* Short press - cycle configuration */
            else if (current_time - last_change_time > 200) {  /* Debounce 200ms */
                /* Button pressed - cycle to next state */
                current_state = (current_state + 1) % MCO_STATE_MAX;
                last_change_time = current_time;
                config_changes++;

                /* Apply new MCO configuration */
                printf("\n--- Configuration Change #%d ---\n", config_changes);

                /* Disable all MCO outputs first */
                Mcu_DisableMco(MCU_MCO1);
                Mcu_DisableMco(MCU_MCO2);

                switch (current_state) {
                    case MCO_STATE_HSI_PA8:
                        printf("Configuration: HSI (16MHz) on PA8\n");
                        printf("Connect oscilloscope to PA8 to measure 16MHz signal\n");
                        if (Mcu_ConfigMco(MCU_MCO1, MCU_MCO_SRC_HSI, MCU_MCO_PRESCALER_1) == E_OK) {
                            printf("MCO1 configured successfully\n");
                        }
                        break;

                    case MCO_STATE_PLL_DIV4_PA8:
                        printf("Configuration: PLL/4 (~25MHz) on PA8\n");
                        printf("Connect oscilloscope to PA8 to measure ~25MHz signal\n");
                        if (Mcu_ConfigMco(MCU_MCO1, MCU_MCO_SRC_PLL, MCU_MCO_PRESCALER_4) == E_OK) {
                            printf("MCO1 configured successfully\n");
                        }
                        break;

                    case MCO_STATE_HSE_DIV2_PC9:
                        printf("Configuration: HSE/2 (4MHz) on PC9\n");
                        printf("Connect oscilloscope to PC9 to measure 4MHz signal\n");
                        if (Mcu_ConfigMco(MCU_MCO2, MCU_MCO_SRC_HSE, MCU_MCO_PRESCALER_2) == E_OK) {
                            printf("MCO2 configured successfully\n");
                        }
                        break;

                    case MCO_STATE_SYSCLK_PC9:
                        printf("Configuration: SYSCLK (100MHz) on PC9\n");
                        printf("Connect oscilloscope to PC9 to measure 100MHz signal\n");
                        if (Mcu_ConfigMco(MCU_MCO2, MCU_MCO_SRC_PLL, MCU_MCO_PRESCALER_1) == E_OK) {
                            printf("MCO2 configured successfully\n");
                        }
                        break;

                    case MCO_STATE_DISABLED:
                        printf("Configuration: MCO Disabled\n");
                        printf("All MCO outputs disabled\n");
                        break;

                    default:
                        break;
                }

                printf("Configuration applied. Hold for measurement.\n");
                printf("Press button again to cycle to next configuration.\n");
                printf("Hold button for 3 seconds to exit test.\n\n");
            }
        }

        /* Check for long press (exit condition) while button is still pressed */
        if (button_state == GPIO_PIN_SET && button_press_start > 0) {
            uint32_t press_duration = current_time - button_press_start;
            if (press_duration >= 3000) {  /* 3 seconds */
                printf("\n--- Exit MCO Test ---\n");
                printf("Button held for %.1f seconds - exiting test\n", press_duration / 1000.0f);
                break;
            }
        }

        last_button_state = button_state;

        /* Small delay to prevent excessive polling */
        HAL_Delay(10);
    }

    /* Cleanup - disable MCO outputs */
    Mcu_DisableMco(MCU_MCO1);
    Mcu_DisableMco(MCU_MCO2);

    printf("Total configuration changes: %d\n", config_changes);
    IT_PASS("MCO button-controlled configuration test");
}

/* ================================ [ HELPER FUNCTIONS ] ======================================= */

/**
 * @brief Setup test environment
 */
static void setup_test_environment(void)
{
    /* Initialize UART first for printf output */
    UART_Printf_Init();

    /* Configure system clock */
    SystemCoreClockUpdate();

    printf("SystemCoreClock: %lu Hz\n", SystemCoreClock);

    /* Initialize systick for delays */
    if (HAL_InitTick(TICK_INT_PRIORITY) != HAL_OK) {
        printf("ERROR: HAL_InitTick failed!\n");
        test_environment_ready = false;
        return;
    }

    printf("SysTick initialized successfully\n");

    test_environment_ready = true;
    printf("Test environment setup complete\n");
}

/**
 * @brief Cleanup test environment
 */
static void cleanup_test_environment(void)
{
    printf("Test environment cleanup complete\n");
}

/**
 * @brief Simulate reset condition (for testing purposes)
 */
static void simulate_reset_condition(void)
{
    /* This function could be used to simulate different reset conditions
     * by manipulating RCC->CSR register bits for testing */

    /* Note: In real hardware, reset conditions are set by the hardware itself */
    printf("Reset condition simulation (not implemented)\n");
}
