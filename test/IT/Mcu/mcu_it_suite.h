/**
 * STM32F4 AUTOSAR MCAL - MCU Driver Integration Test Suite Header
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Header file for MCU Integration Test Suite
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include "Std_Types.h"
#include "Mcu.h"
#include <stdint.h>
#include <stdbool.h>

/* ================================ [ MACROS    ] ============================================== */
/* Test suite version information */
#define MCU_IT_SUITE_VENDOR_ID          0xFFFF
#define MCU_IT_SUITE_MODULE_ID          MODULE_ID_MCU
#define MCU_IT_SUITE_SW_MAJOR_VERSION   1
#define MCU_IT_SUITE_SW_MINOR_VERSION   0
#define MCU_IT_SUITE_SW_PATCH_VERSION   0

/* Test result macros */
#define IT_TEST_PASS                    0
#define IT_TEST_FAIL                    1

/* Test configuration macros */
#define MCU_IT_CLOCK_TEST_TIMEOUT       1000U   /* 1 second timeout */
#define MCU_IT_DELAY_TEST_DURATION      500U    /* 500ms delay test */
#define MCU_IT_RESET_TEST_DELAY         3000U   /* 3 seconds before reset */

/* ================================ [ TYPES     ] ============================================== */
/**
 * @brief MCU Integration Test Result Type
 */
typedef uint8_t Mcu_It_TestResultType;

/**
 * @brief MCU Integration Test Function Pointer Type
 */
typedef void (*Mcu_It_TestFunctionType)(void);

/**
 * @brief MCU Integration Test Suite Configuration
 */
typedef struct {
    uint32_t testTimeout;           /* Test timeout in milliseconds */
    boolean enableHardwareTests;    /* Enable hardware-specific tests */
    boolean enableErrorDetection;   /* Enable error detection tests */
    boolean enableLowPowerTests;    /* Enable low power mode tests */
} Mcu_It_ConfigType;

/* ================================ [ DECLARES  ] ============================================== */
/* Test suite functions */
extern void IT_Mcu_Init_Test(void);
extern void IT_Mcu_InitClock_Test(void);
extern void IT_Mcu_GetResetReason_Test(void);
extern void IT_Mcu_ClearResetFlags_Test(void);
extern void IT_Mcu_PerformReset_Test(void);
extern void IT_Mcu_GetVersionInfo_Test(void);
extern void IT_Mcu_SetMode_Test(void);
extern void IT_Mcu_Error_Detection_Test(void);
extern void IT_Mcu_Hardware_Integration_Test(void);
extern void IT_Mcu_SysTick_Test(void);

/* Helper functions */
extern void Mcu_It_Init(const Mcu_It_ConfigType* config);
extern void Mcu_It_DeInit(void);
extern Mcu_It_TestResultType Mcu_It_RunTest(Mcu_It_TestFunctionType testFunction);
extern void Mcu_It_PrintResults(void);
extern uint32_t Mcu_It_GetPassCount(void);
extern uint32_t Mcu_It_GetFailCount(void);

/* Hardware test helpers */
extern void Mcu_It_SetupHardware(void);
extern void Mcu_It_CleanupHardware(void);
extern boolean Mcu_It_VerifyClockFrequency(uint32_t expectedHz);
extern boolean Mcu_It_VerifyResetReason(Mcu_ResetType expectedReason);

/* ================================ [ DATAS     ] ============================================== */
/* Default test configuration */
extern const Mcu_It_ConfigType Mcu_It_DefaultConfig;

/* ================================ [ FUNCTIONS ] ============================================== */
