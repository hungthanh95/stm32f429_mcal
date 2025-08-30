/**
 * STM32F4 AUTOSAR MCAL - PORT Driver Integration Test Configuration
 * Copyright (C) 2025 STM32F4 Implementation
 * 
 * Integration Test configuration and definitions for PORT Driver
 */

#ifndef PORT_IT_CONFIG_H
#define PORT_IT_CONFIG_H

/* ================================ [ INCLUDES  ] ============================================== */
#include "Port.h"
#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ================================ [ MACROS    ] ============================================== */

/* Test Configuration */
#define IT_PORT_MAX_TEST_DURATION_MS    10000   /* Maximum test duration */
#define IT_PORT_LED_BLINK_DELAY_MS      200     /* LED blink delay */
#define IT_PORT_BUTTON_DEBOUNCE_MS      50      /* Button debounce time */

/* Test Pin Definitions for STM32F429 Discovery */
#define IT_PORT_LED_GREEN               PORT_PIN_ID(PORT_G, 13)  /* LD4 Green LED */
#define IT_PORT_LED_RED                 PORT_PIN_ID(PORT_G, 14)  /* LD3 Red LED */
#define IT_PORT_USER_BUTTON             PORT_PIN_ID(PORT_A, 0)   /* User Button B1 */

/* Additional test pins */
#define IT_PORT_TEST_PIN_A1             PORT_PIN_ID(PORT_A, 1)   /* Test pin PA1 */
#define IT_PORT_TEST_PIN_A2             PORT_PIN_ID(PORT_A, 2)   /* Test pin PA2 */
#define IT_PORT_TEST_PIN_B0             PORT_PIN_ID(PORT_B, 0)   /* Test pin PB0 */
#define IT_PORT_TEST_PIN_C0             PORT_PIN_ID(PORT_C, 0)   /* Test pin PC0 */

/* Communication pins */
#define IT_PORT_CAN1_RX                 PORT_PIN_ID(PORT_A, 11)  /* CAN1_RX */
#define IT_PORT_CAN1_TX                 PORT_PIN_ID(PORT_A, 12)  /* CAN1_TX */
#define IT_PORT_USART1_TX               PORT_PIN_ID(PORT_A, 9)   /* USART1_TX */
#define IT_PORT_USART1_RX               PORT_PIN_ID(PORT_A, 10)  /* USART1_RX */

/* Test Result Codes */
#define IT_PORT_TEST_PASS               0
#define IT_PORT_TEST_FAIL               1
#define IT_PORT_TEST_SKIP               2

/* Test Categories */
#define IT_PORT_CAT_BASIC               0x01
#define IT_PORT_CAT_ADVANCED            0x02
#define IT_PORT_CAT_ERROR_HANDLING      0x04
#define IT_PORT_CAT_HARDWARE            0x08
#define IT_PORT_CAT_INTEGRATION         0x10

/* ================================ [ TYPES     ] ============================================== */

/* Test case structure */
typedef struct {
    const char* name;
    void (*testFunction)(void);
    uint8_t category;
    uint32_t timeoutMs;
    boolean enabled;
} IT_Port_TestCase_t;

/* Test result structure */
typedef struct {
    uint32_t totalTests;
    uint32_t passedTests;
    uint32_t failedTests;
    uint32_t skippedTests;
    uint32_t executionTimeMs;
} IT_Port_TestResult_t;

/* Test configuration structure */
typedef struct {
    uint8_t enabledCategories;
    boolean verboseOutput;
    boolean hardwareLoopback;
    boolean manualVerification;
    uint32_t maxExecutionTimeMs;
} IT_Port_TestConfig_t;

/* Hardware test configuration */
typedef struct {
    Port_PinType inputPin;
    Port_PinType outputPin;
    Port_PinLevelType expectedLevel;
    uint32_t delayMs;
} IT_Port_HardwareTest_t;

/* ================================ [ DECLARES  ] ============================================== */

/* Test configuration functions */
extern const IT_Port_TestConfig_t* IT_Port_GetDefaultConfig(void);
extern void IT_Port_SetTestConfig(const IT_Port_TestConfig_t* config);

/* Test execution functions */
extern IT_Port_TestResult_t IT_Port_RunAllTests(void);
extern IT_Port_TestResult_t IT_Port_RunCategoryTests(uint8_t category);
extern void IT_Port_RunSingleTest(const IT_Port_TestCase_t* testCase);

/* Test utility functions */
extern void IT_Port_InitTestEnvironment(void);
extern void IT_Port_CleanupTestEnvironment(void);
extern boolean IT_Port_VerifyHardwareSetup(void);

/* Hardware test functions */
extern boolean IT_Port_TestLEDFunctionality(void);
extern boolean IT_Port_TestButtonFunctionality(void);
extern boolean IT_Port_TestPinToggle(Port_PinType pin);
extern boolean IT_Port_TestCommunicationPins(void);

/* ================================ [ DATAS     ] ============================================== */

/* Test configurations for different scenarios */
extern const Port_ConfigType IT_Port_BasicTestConfig;
extern const Port_ConfigType IT_Port_AdvancedTestConfig;
extern const Port_ConfigType IT_Port_CommunicationTestConfig;

/* Hardware test configurations */
extern const IT_Port_HardwareTest_t IT_Port_LEDTests[];
extern const IT_Port_HardwareTest_t IT_Port_ButtonTests[];

#ifdef __cplusplus
}
#endif

#endif /* PORT_IT_CONFIG_H */
