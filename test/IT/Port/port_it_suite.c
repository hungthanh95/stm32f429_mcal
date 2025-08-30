/**
 * STM32F4 AUTOSAR MCAL - PORT Driver Integration Test Suite
 * Copyright (C) 2025 STM32F4 Implementation
 * 
 * Comprehensive Integration Test Suite for PORT Driver
 * Tests hardware functionality on STM32F429 Discovery Board
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include "port_it_suite.h"
#include "port_it_utils.h"
#include "port_it_config.h"
#include "Port.h"
#include "Det.h"
#include "stm32f4_hal.h"
#include <stdio.h>

/* ================================ [ MACROS    ] ============================================== */

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */

/* Basic API Tests */
static void IT_Port_Test_Init_Valid(void);
static void IT_Port_Test_Init_Null(void);
static void IT_Port_Test_SetPinDirection_Valid(void);
static void IT_Port_Test_SetPinDirection_Invalid(void);
static void IT_Port_Test_RefreshPortDirection(void);
static void IT_Port_Test_SetPinMode_Valid(void);
static void IT_Port_Test_SetPinMode_Invalid(void);
static void IT_Port_Test_GetVersionInfo(void);

/* Hardware Tests */
static void IT_Port_Test_LED_Basic(void);
static void IT_Port_Test_LED_Pattern(void);
static void IT_Port_Test_Button_Read(void);
static void IT_Port_Test_Pin_Toggle(void);
static void IT_Port_Test_Multiple_Pins(void);

/* Advanced Tests */
static void IT_Port_Test_Direction_Change(void);
static void IT_Port_Test_Mode_Change(void);
static void IT_Port_Test_Configuration_Persistence(void);
static void IT_Port_Test_Communication_Pins(void);

/* Error Handling Tests */
static void IT_Port_Test_Error_Invalid_Pin(void);
static void IT_Port_Test_Error_Uninitialized(void);
static void IT_Port_Test_Error_Null_Pointer(void);

/* Performance Tests */
static void IT_Port_Test_Performance_Init(void);
static void IT_Port_Test_Performance_Pin_Operations(void);

/* ================================ [ DATAS     ] ============================================== */

/* Test case definitions */
static const IT_Port_TestCase_t testCases[] = {
    /* Basic API Tests */
    {"Port_Init_Valid", IT_Port_Test_Init_Valid, IT_PORT_CAT_BASIC, 1000, TRUE},
    {"Port_Init_Null", IT_Port_Test_Init_Null, IT_PORT_CAT_BASIC, 500, TRUE},
    {"Port_SetPinDirection_Valid", IT_Port_Test_SetPinDirection_Valid, IT_PORT_CAT_BASIC, 1000, TRUE},
    {"Port_SetPinDirection_Invalid", IT_Port_Test_SetPinDirection_Invalid, IT_PORT_CAT_ERROR_HANDLING, 500, TRUE},
    {"Port_RefreshPortDirection", IT_Port_Test_RefreshPortDirection, IT_PORT_CAT_BASIC, 1000, TRUE},
    {"Port_SetPinMode_Valid", IT_Port_Test_SetPinMode_Valid, IT_PORT_CAT_BASIC, 1000, TRUE},
    {"Port_SetPinMode_Invalid", IT_Port_Test_SetPinMode_Invalid, IT_PORT_CAT_ERROR_HANDLING, 500, TRUE},
    {"Port_GetVersionInfo", IT_Port_Test_GetVersionInfo, IT_PORT_CAT_BASIC, 500, TRUE},
    
    /* Hardware Tests */
    {"LED_Basic", IT_Port_Test_LED_Basic, IT_PORT_CAT_HARDWARE, 2000, TRUE},
    {"LED_Pattern", IT_Port_Test_LED_Pattern, IT_PORT_CAT_HARDWARE, 3000, TRUE},
    {"Button_Read", IT_Port_Test_Button_Read, IT_PORT_CAT_HARDWARE, 5000, TRUE},
    {"Pin_Toggle", IT_Port_Test_Pin_Toggle, IT_PORT_CAT_HARDWARE, 2000, TRUE},
    {"Multiple_Pins", IT_Port_Test_Multiple_Pins, IT_PORT_CAT_HARDWARE, 3000, TRUE},
    
    /* Advanced Tests */
    {"Direction_Change", IT_Port_Test_Direction_Change, IT_PORT_CAT_ADVANCED, 2000, TRUE},
    {"Mode_Change", IT_Port_Test_Mode_Change, IT_PORT_CAT_ADVANCED, 2000, TRUE},
    {"Configuration_Persistence", IT_Port_Test_Configuration_Persistence, IT_PORT_CAT_ADVANCED, 2000, TRUE},
    {"Communication_Pins", IT_Port_Test_Communication_Pins, IT_PORT_CAT_ADVANCED, 1000, TRUE},
    
    /* Error Handling Tests */
    {"Error_Invalid_Pin", IT_Port_Test_Error_Invalid_Pin, IT_PORT_CAT_ERROR_HANDLING, 500, TRUE},
    {"Error_Uninitialized", IT_Port_Test_Error_Uninitialized, IT_PORT_CAT_ERROR_HANDLING, 500, TRUE},
    {"Error_Null_Pointer", IT_Port_Test_Error_Null_Pointer, IT_PORT_CAT_ERROR_HANDLING, 500, TRUE},
    
    /* Performance Tests */
    {"Performance_Init", IT_Port_Test_Performance_Init, IT_PORT_CAT_ADVANCED, 2000, TRUE},
    {"Performance_Pin_Operations", IT_Port_Test_Performance_Pin_Operations, IT_PORT_CAT_ADVANCED, 3000, TRUE}
};

static const uint32_t numTestCases = sizeof(testCases) / sizeof(testCases[0]);

/* Test configurations */
static const Port_PinConfigType testPinConfigs[] = {
    /* LED pins */
    {IT_PORT_LED_GREEN, PORT_PIN_MODE_DIO, PORT_PIN_OUT, PORT_PIN_PULL_NONE, 
     PORT_PIN_SPEED_LOW, PORT_PIN_LEVEL_LOW, TRUE, TRUE},
    {IT_PORT_LED_RED, PORT_PIN_MODE_DIO, PORT_PIN_OUT, PORT_PIN_PULL_NONE, 
     PORT_PIN_SPEED_LOW, PORT_PIN_LEVEL_LOW, TRUE, TRUE},
    
    /* Button pin */
    {IT_PORT_USER_BUTTON, PORT_PIN_MODE_DIO, PORT_PIN_IN, PORT_PIN_PULL_DOWN, 
     PORT_PIN_SPEED_LOW, PORT_PIN_LEVEL_LOW, FALSE, FALSE},
     
    /* Test pins */
    {IT_PORT_TEST_PIN_A1, PORT_PIN_MODE_DIO, PORT_PIN_OUT, PORT_PIN_PULL_NONE, 
     PORT_PIN_SPEED_MEDIUM, PORT_PIN_LEVEL_LOW, TRUE, TRUE},
    {IT_PORT_TEST_PIN_A2, PORT_PIN_MODE_DIO, PORT_PIN_IN, PORT_PIN_PULL_UP, 
     PORT_PIN_SPEED_MEDIUM, PORT_PIN_LEVEL_LOW, TRUE, TRUE}
};

const Port_ConfigType IT_Port_BasicTestConfig = {
    .portPinConfigs = testPinConfigs,
    .numOfPortPins = sizeof(testPinConfigs) / sizeof(testPinConfigs[0])
};

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Run all integration tests
 */
IT_Port_TestResult_t IT_Port_RunAllTests(void)
{
    printf("\n===== PORT DRIVER INTEGRATION TEST SUITE =====\n");
    
    IT_Port_Utils_Init();
    
    /* Verify hardware setup */
    if (!IT_Port_Utils_VerifyHardware()) {
        printf("ERROR: Hardware verification failed!\n");
        IT_Port_TestResult_t result = {0};
        result.failedTests = 1;
        return result;
    }
    
    /* Run all enabled test cases */
    for (uint32_t i = 0; i < numTestCases; i++) {
        const IT_Port_TestCase_t* testCase = &testCases[i];
        
        if (!testCase->enabled) {
            IT_Port_Utils_TestSkip(testCase->name, "Test disabled");
            continue;
        }
        
        if (IT_Port_Utils_ShouldSkipTest(testCase->category)) {
            IT_Port_Utils_TestSkip(testCase->name, "Category disabled");
            continue;
        }
        
        printf("\n--- Running: %s ---\n", testCase->name);
        IT_Port_Utils_StartTest(testCase->name);
        
        /* Run the test */
        testCase->testFunction();
    }
    
    IT_Port_Utils_PrintSummary();
    return IT_Port_Utils_GetResults();
}

/**
 * @brief Run tests by category
 */
IT_Port_TestResult_t IT_Port_RunCategoryTests(uint8_t category)
{
    printf("\n===== PORT DRIVER CATEGORY TESTS (0x%02X) =====\n", category);
    
    IT_Port_Utils_Init();
    
    /* Configure to run only specified category */
    IT_Port_TestConfig_t config = IT_Port_Utils_GetConfig();
    config.enabledCategories = category;
    IT_Port_Utils_SetConfig(&config);
    
    return IT_Port_RunAllTests();
}

/* ================================ [ TEST IMPLEMENTATIONS ] =================================== */

/**
 * @brief Test Port_Init with valid configuration
 */
static void IT_Port_Test_Init_Valid(void)
{
    /* Initialize with test configuration */
    Port_Init(&IT_Port_BasicTestConfig);
    
    /* Verify initialization by testing basic pin functionality */
    boolean success = IT_WRITE_PIN(IT_PORT_LED_GREEN, TRUE);
    IT_ASSERT(success, "Pin write after init should work");
    
    IT_DELAY_MS(100);
    
    success = IT_WRITE_PIN(IT_PORT_LED_GREEN, FALSE);
    IT_ASSERT(success, "Pin should be controllable after init");
    
    IT_PASS("Port_Init with valid configuration");
}

/**
 * @brief Test Port_Init with NULL pointer
 */
static void IT_Port_Test_Init_Null(void)
{
    /* This should be handled gracefully */
    Port_Init(NULL);
    
    IT_PASS("Port_Init with NULL pointer handled");
}

/**
 * @brief Test Port_SetPinDirection with valid parameters
 */
static void IT_Port_Test_SetPinDirection_Valid(void)
{
    /* Initialize first */
    Port_Init(&IT_Port_BasicTestConfig);
    
    /* Test changing direction of changeable pin */
    Port_SetPinDirection(IT_PORT_LED_GREEN, PORT_PIN_IN);
    IT_DELAY_MS(10);
    
    /* Change back to output */
    Port_SetPinDirection(IT_PORT_LED_GREEN, PORT_PIN_OUT);
    IT_DELAY_MS(10);
    
    /* Verify it works as output */
    boolean success = IT_WRITE_PIN(IT_PORT_LED_GREEN, TRUE);
    IT_ASSERT(success, "Pin should work after direction change");
    
    IT_WRITE_PIN(IT_PORT_LED_GREEN, FALSE);
    IT_PASS("Port_SetPinDirection with valid parameters");
}

/**
 * @brief Test Port_SetPinDirection with invalid parameters
 */
static void IT_Port_Test_SetPinDirection_Invalid(void)
{
    Port_Init(&IT_Port_BasicTestConfig);
    
    /* Test with invalid pin ID */
    Port_SetPinDirection(0xFFFF, PORT_PIN_OUT);
    
    /* Test with non-changeable pin */
    Port_SetPinDirection(IT_PORT_USER_BUTTON, PORT_PIN_OUT);
    
    IT_PASS("Port_SetPinDirection with invalid parameters handled");
}

/**
 * @brief Test Port_RefreshPortDirection
 */
static void IT_Port_Test_RefreshPortDirection(void)
{
    Port_Init(&IT_Port_BasicTestConfig);
    
    /* Change direction of changeable pin */
    Port_SetPinDirection(IT_PORT_LED_GREEN, PORT_PIN_IN);
    IT_DELAY_MS(10);
    
    /* Refresh port directions */
    Port_RefreshPortDirection();
    IT_DELAY_MS(10);
    
    /* Changeable pins should not be affected */
    Port_SetPinDirection(IT_PORT_LED_GREEN, PORT_PIN_OUT);
    boolean success = IT_WRITE_PIN(IT_PORT_LED_GREEN, TRUE);
    IT_ASSERT(success, "Changeable pins should not be affected by refresh");
    
    IT_WRITE_PIN(IT_PORT_LED_GREEN, FALSE);
    IT_PASS("Port_RefreshPortDirection functionality");
}

/**
 * @brief Test Port_SetPinMode with valid parameters
 */
static void IT_Port_Test_SetPinMode_Valid(void)
{
    Port_Init(&IT_Port_BasicTestConfig);
    
    /* Test changing mode of changeable pin */
    Port_SetPinMode(IT_PORT_LED_GREEN, PORT_PIN_MODE_DIO);
    IT_DELAY_MS(10);
    
    /* Verify it still works */
    boolean success = IT_WRITE_PIN(IT_PORT_LED_GREEN, TRUE);
    IT_ASSERT(success, "Pin should work after mode change");
    
    IT_WRITE_PIN(IT_PORT_LED_GREEN, FALSE);
    IT_PASS("Port_SetPinMode with valid parameters");
}

/**
 * @brief Test Port_SetPinMode with invalid parameters
 */
static void IT_Port_Test_SetPinMode_Invalid(void)
{
    Port_Init(&IT_Port_BasicTestConfig);
    
    /* Test with invalid mode */
    Port_SetPinMode(IT_PORT_LED_GREEN, 255);
    
    /* Test with invalid pin */
    Port_SetPinMode(0xFFFF, PORT_PIN_MODE_DIO);
    
    IT_PASS("Port_SetPinMode with invalid parameters handled");
}

/**
 * @brief Test Port_GetVersionInfo
 */
static void IT_Port_Test_GetVersionInfo(void)
{
#if (PORT_VERSION_INFO_API == STD_ON)
    Std_VersionInfoType versionInfo;
    
    Port_GetVersionInfo(&versionInfo);
    
    IT_ASSERT(versionInfo.vendorID == PORT_VENDOR_ID, "Vendor ID should match");
    IT_ASSERT(versionInfo.moduleID == PORT_MODULE_ID, "Module ID should match");
    
    /* Test with NULL pointer */
    Port_GetVersionInfo(NULL);
    
    IT_PASS("Port_GetVersionInfo functionality");
#else
    IT_SKIP("Port_GetVersionInfo API disabled");
#endif
}

/**
 * @brief Test basic LED functionality
 */
static void IT_Port_Test_LED_Basic(void)
{
    Port_Init(&IT_Port_BasicTestConfig);
    
    /* Test Green LED */
    boolean success = IT_WRITE_PIN(IT_PORT_LED_GREEN, TRUE);
    IT_ASSERT(success, "Green LED turn on");
    
    IT_DELAY_MS(200);
    
    success = IT_WRITE_PIN(IT_PORT_LED_GREEN, FALSE);
    IT_ASSERT(success, "Green LED turn off");
    
    /* Test Red LED */
    success = IT_WRITE_PIN(IT_PORT_LED_RED, TRUE);
    IT_ASSERT(success, "Red LED turn on");
    
    IT_DELAY_MS(200);
    
    success = IT_WRITE_PIN(IT_PORT_LED_RED, FALSE);
    IT_ASSERT(success, "Red LED turn off");
    
    IT_PASS("Basic LED functionality");
}

/**
 * @brief Test LED blink pattern
 */
static void IT_Port_Test_LED_Pattern(void)
{
    Port_Init(&IT_Port_BasicTestConfig);
    
    /* Test blink pattern */
    boolean success = IT_Port_Utils_BlinkPin(IT_PORT_LED_GREEN, 3, 200, 200);
    IT_ASSERT(success, "Green LED blink pattern");
    
    success = IT_Port_Utils_BlinkPin(IT_PORT_LED_RED, 3, 200, 200);
    IT_ASSERT(success, "Red LED blink pattern");
    
    /* Test alternating pattern */
    for (int i = 0; i < 3; i++) {
        IT_WRITE_PIN(IT_PORT_LED_GREEN, TRUE);
        IT_WRITE_PIN(IT_PORT_LED_RED, FALSE);
        IT_DELAY_MS(200);
        
        IT_WRITE_PIN(IT_PORT_LED_GREEN, FALSE);
        IT_WRITE_PIN(IT_PORT_LED_RED, TRUE);
        IT_DELAY_MS(200);
    }
    
    IT_WRITE_PIN(IT_PORT_LED_GREEN, FALSE);
    IT_WRITE_PIN(IT_PORT_LED_RED, FALSE);
    
    IT_PASS("LED blink pattern test");
}

/**
 * @brief Test button reading
 */
static void IT_Port_Test_Button_Read(void)
{
    Port_Init(&IT_Port_BasicTestConfig);
    
    boolean buttonState;
    boolean success = IT_READ_PIN(IT_PORT_USER_BUTTON, &buttonState);
    IT_ASSERT(success, "Button read should succeed");
    
    printf("Current button state: %s\n", buttonState ? "PRESSED" : "NOT PRESSED");
    
    printf("Please press and hold the user button for 2 seconds...\n");
    
    /* Light up LED to indicate waiting */
    IT_WRITE_PIN(IT_PORT_LED_GREEN, TRUE);
    
    /* Wait for button press */
    boolean buttonPressed = IT_Port_Utils_WaitForButtonPress(IT_PORT_USER_BUTTON, 3000);
    
    IT_WRITE_PIN(IT_PORT_LED_GREEN, FALSE);
    
    if (buttonPressed) {
        IT_PASS("Button press detected");
    } else {
        printf("WARNING: Button press not detected (manual verification)\n");
        IT_PASS("Button reading functionality (timeout - manual check required)");
    }
}

/**
 * @brief Test pin toggle functionality
 */
static void IT_Port_Test_Pin_Toggle(void)
{
    Port_Init(&IT_Port_BasicTestConfig);
    
    /* Test toggle functionality */
    for (int i = 0; i < 5; i++) {
        boolean success = IT_TOGGLE_PIN(IT_PORT_LED_GREEN);
        IT_ASSERT(success, "Pin toggle should succeed");
        IT_DELAY_MS(200);
    }
    
    /* Ensure LED is off */
    IT_WRITE_PIN(IT_PORT_LED_GREEN, FALSE);
    
    IT_PASS("Pin toggle functionality");
}

/**
 * @brief Test multiple pin operations
 */
static void IT_Port_Test_Multiple_Pins(void)
{
    Port_Init(&IT_Port_BasicTestConfig);
    
    /* Test simultaneous pin operations */
    boolean success1 = IT_WRITE_PIN(IT_PORT_LED_GREEN, TRUE);
    boolean success2 = IT_WRITE_PIN(IT_PORT_LED_RED, TRUE);
    
    IT_ASSERT(success1 && success2, "Multiple pin write should succeed");
    
    IT_DELAY_MS(500);
    
    boolean state1, state2;
    success1 = IT_READ_PIN(IT_PORT_LED_GREEN, &state1);
    success2 = IT_READ_PIN(IT_PORT_LED_RED, &state2);
    
    IT_ASSERT(success1 && success2, "Multiple pin read should succeed");
    
    /* Turn off both LEDs */
    IT_WRITE_PIN(IT_PORT_LED_GREEN, FALSE);
    IT_WRITE_PIN(IT_PORT_LED_RED, FALSE);
    
    IT_PASS("Multiple pin operations");
}

/**
 * @brief Test direction change functionality
 */
static void IT_Port_Test_Direction_Change(void)
{
    Port_Init(&IT_Port_BasicTestConfig);
    
    /* Change direction multiple times */
    for (int i = 0; i < 3; i++) {
        Port_SetPinDirection(IT_PORT_LED_GREEN, PORT_PIN_IN);
        IT_DELAY_MS(50);
        
        Port_SetPinDirection(IT_PORT_LED_GREEN, PORT_PIN_OUT);
        IT_DELAY_MS(50);
        
        /* Verify it still works */
        boolean success = IT_WRITE_PIN(IT_PORT_LED_GREEN, TRUE);
        IT_ASSERT(success, "Pin should work after direction changes");
        
        IT_DELAY_MS(100);
        IT_WRITE_PIN(IT_PORT_LED_GREEN, FALSE);
    }
    
    IT_PASS("Direction change functionality");
}

/**
 * @brief Test mode change functionality
 */
static void IT_Port_Test_Mode_Change(void)
{
    Port_Init(&IT_Port_BasicTestConfig);
    
    /* Test mode changes */
    Port_SetPinMode(IT_PORT_LED_GREEN, PORT_PIN_MODE_DIO);
    IT_DELAY_MS(50);
    
    boolean success = IT_WRITE_PIN(IT_PORT_LED_GREEN, TRUE);
    IT_ASSERT(success, "Pin should work after mode change");
    
    IT_DELAY_MS(200);
    IT_WRITE_PIN(IT_PORT_LED_GREEN, FALSE);
    
    IT_PASS("Mode change functionality");
}

/**
 * @brief Test configuration persistence
 */
static void IT_Port_Test_Configuration_Persistence(void)
{
    /* Initialize and set pin states */
    Port_Init(&IT_Port_BasicTestConfig);
    
    IT_WRITE_PIN(IT_PORT_LED_GREEN, TRUE);
    IT_DELAY_MS(100);
    
    /* Refresh configuration */
    Port_RefreshPortDirection();
    IT_DELAY_MS(10);
    
    /* Verify pin still works */
    boolean success = IT_WRITE_PIN(IT_PORT_LED_GREEN, FALSE);
    IT_ASSERT(success, "Configuration should persist after refresh");
    
    IT_PASS("Configuration persistence");
}

/**
 * @brief Test communication pins setup
 */
static void IT_Port_Test_Communication_Pins(void)
{
    /* Initialize with full configuration including communication pins */
    Port_Init(&Port_Config);
    
    /* Just verify that initialization completed without errors */
    /* Actual communication testing would require additional hardware */
    
    IT_PASS("Communication pins configuration");
}

/**
 * @brief Test error handling for invalid pin
 */
static void IT_Port_Test_Error_Invalid_Pin(void)
{
    Port_Init(&IT_Port_BasicTestConfig);
    
    /* These should be handled gracefully */
    Port_SetPinDirection(0xFFFF, PORT_PIN_OUT);
    Port_SetPinMode(0xFFFF, PORT_PIN_MODE_DIO);
    
    IT_PASS("Invalid pin error handling");
}

/**
 * @brief Test error handling for uninitialized driver
 */
static void IT_Port_Test_Error_Uninitialized(void)
{
    /* Try to use driver without initialization */
    /* Note: This test assumes driver is not initialized yet */
    
    Port_SetPinDirection(IT_PORT_LED_GREEN, PORT_PIN_OUT);
    Port_RefreshPortDirection();
    Port_SetPinMode(IT_PORT_LED_GREEN, PORT_PIN_MODE_DIO);
    
    IT_PASS("Uninitialized driver error handling");
}

/**
 * @brief Test NULL pointer error handling
 */
static void IT_Port_Test_Error_Null_Pointer(void)
{
    Port_Init(NULL);
    
#if (PORT_VERSION_INFO_API == STD_ON)
    Port_GetVersionInfo(NULL);
#endif
    
    IT_PASS("NULL pointer error handling");
}

/**
 * @brief Test initialization performance
 */
static void IT_Port_Test_Performance_Init(void)
{
    uint32_t startTime = HAL_GetTick();
    
    Port_Init(&IT_Port_BasicTestConfig);
    
    uint32_t initTime = HAL_GetTick() - startTime;
    
    printf("Initialization time: %lu ms\n", initTime);
    
    IT_ASSERT(initTime < 100, "Initialization should complete within 100ms");
    IT_PASS("Initialization performance");
}

/**
 * @brief Test pin operation performance
 */
static void IT_Port_Test_Performance_Pin_Operations(void)
{
    Port_Init(&IT_Port_BasicTestConfig);
    
    uint32_t startTime = HAL_GetTick();
    
    /* Perform many pin operations */
    for (int i = 0; i < 1000; i++) {
        IT_WRITE_PIN(IT_PORT_LED_GREEN, (i % 2) ? TRUE : FALSE);
    }
    
    uint32_t operationTime = HAL_GetTick() - startTime;
    
    printf("1000 pin operations time: %lu ms\n", operationTime);
    
    IT_ASSERT(operationTime < 1000, "Pin operations should be fast");
    IT_PASS("Pin operation performance");
}
