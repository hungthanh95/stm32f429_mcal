/**
 * Port Module Unit Tests - Simple Framework Version
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Comprehensive unit tests for AUTOSAR Port Driver using simple test framework
 * Converted from Google Test to avoid toolchain dependencies
 */

#include <stdio.h>
#include <string.h>

/* Mock includes before real includes */
#include "../../common/mocks/mock_stm32f4_hal.h"
#include "../../common/mocks/mock_det.h"

/* Include Port module under test */
extern "C" {
    #include "Port.h"
}

/* Simple test framework */
static int total_tests = 0;
static int passed_tests = 0;
static int failed_tests = 0;

#define TEST_START(name) \
    do { \
        printf("Running test: %s ... ", name); \
        total_tests++; \
    } while(0)

#define TEST_PASS() \
    do { \
        printf("PASSED\n"); \
        passed_tests++; \
        return; \
    } while(0)

#define TEST_FAIL(msg) \
    do { \
        printf("FAILED: %s\n", msg); \
        failed_tests++; \
        return; \
    } while(0)

#define EXPECT_EQ(expected, actual) \
    do { \
        if ((expected) != (actual)) { \
            char msg[256]; \
            sprintf(msg, "Expected %lu, got %lu", (unsigned long)(expected), (unsigned long)(actual)); \
            TEST_FAIL(msg); \
        } \
    } while(0)

#define EXPECT_PTR_EQ(expected, actual) \
    do { \
        if ((expected) != (actual)) { \
            char msg[256]; \
            sprintf(msg, "Expected %p, got %p", (void*)(expected), (void*)(actual)); \
            TEST_FAIL(msg); \
        } \
    } while(0)

#define EXPECT_TRUE(condition) \
    do { \
        if (!(condition)) { \
            TEST_FAIL("Expected true"); \
        } \
    } while(0)

/* Helper function to create a basic valid configuration */
static Port_ConfigType* CreateValidConfig() {
    static Port_PinConfigType pinConfigs[] = {
        {
            .pinId = PORT_PIN_ID(PORT_G, 13),
            .pinMode = PORT_PIN_MODE_DIO,
            .pinDirection = PORT_PIN_OUT,
            .pinPull = PORT_PIN_PULL_NONE,
            .pinSpeed = PORT_PIN_SPEED_LOW,
            .pinLevel = PORT_PIN_LEVEL_LOW,
            .isDirectionChangeable = TRUE,
            .isModeChangeable = TRUE
        },
        {
            .pinId = PORT_PIN_ID(PORT_A, 0),
            .pinMode = PORT_PIN_MODE_DIO,
            .pinDirection = PORT_PIN_IN,
            .pinPull = PORT_PIN_PULL_DOWN,
            .pinSpeed = PORT_PIN_SPEED_LOW,
            .pinLevel = PORT_PIN_LEVEL_LOW,
            .isDirectionChangeable = FALSE,
            .isModeChangeable = FALSE
        }
    };
    
    static Port_ConfigType config = {
        .portPinConfigs = pinConfigs,
        .numOfPortPins = 2
    };
    
    return &config;
}

/* Helper function to check if specific DET error was reported */
static bool check_det_error_reported(uint16_t ModuleId, uint8_t ApiId, uint8_t ErrorId) {
    return mock_det_was_error_reported(ModuleId, ApiId, ErrorId);
}

/* Test Setup/Teardown */
static void SetUp() {
    /* Reset all mock states before each test */
    mock_hal_reset();
    mock_det_reset();
}

/* ================================ [ PORT_INIT TESTS ] ========================================= */

static void Port_Init_ValidConfig_Success() {
    TEST_START("Port_Init_ValidConfig_Success");
    SetUp();
    
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    
    // Act
    Port_Init(config);
    
    // Assert
    EXPECT_EQ(9, mock_hal_state.rcc_clock_enable_call_count); // All GPIO clocks enabled
    EXPECT_EQ(2, mock_hal_state.hal_gpio_init_call_count);    // 2 pins configured
    EXPECT_EQ(1, mock_hal_state.hal_gpio_write_pin_call_count); // 1 output pin set
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count); // No errors
    
    TEST_PASS();
}

static void Port_Init_NullPointer_DetError() {
    TEST_START("Port_Init_NullPointer_DetError");
    SetUp();
    
    // Act
    Port_Init(NULL);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(check_det_error_reported(MODULE_ID_PORT, PORT_SID_INIT, PORT_E_PARAM_POINTER));
    EXPECT_EQ(0, mock_hal_state.hal_gpio_init_call_count); // No GPIO init should occur
    
    TEST_PASS();
}

static void Port_Init_ConfiguresClocks() {
    TEST_START("Port_Init_ConfiguresClocks");
    SetUp();
    
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    
    // Act
    Port_Init(config);
    
    // Assert - All 9 GPIO clocks should be enabled
    EXPECT_EQ(9, mock_hal_state.rcc_clock_enable_call_count);
    
    TEST_PASS();
}

static void Port_Init_ConfiguresPinsCorrectly() {
    TEST_START("Port_Init_ConfiguresPinsCorrectly");
    SetUp();
    
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    
    // Act
    Port_Init(config);
    
    // Assert
    EXPECT_EQ(2, mock_hal_state.hal_gpio_init_call_count);
    
    // Check that the last GPIO init was called with correct parameters
    EXPECT_EQ(GPIO_MODE_OUTPUT_PP, mock_hal_state.last_gpio_init_struct.Mode);
    EXPECT_EQ(GPIO_NOPULL, mock_hal_state.last_gpio_init_struct.Pull);
    EXPECT_EQ(GPIO_SPEED_FREQ_LOW, mock_hal_state.last_gpio_init_struct.Speed);
    
    TEST_PASS();
}

/* ================================ [ PORT_SETPINDIRECTION TESTS ] ============================= */

static void Port_SetPinDirection_UninitializedModule_DetError() {
    TEST_START("Port_SetPinDirection_UninitializedModule_DetError");
    SetUp();
    
    // Act
    Port_SetPinDirection(PORT_PIN_ID(PORT_G, 13), PORT_PIN_OUT);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_DIRECTION, PORT_E_UNINIT));
    
    TEST_PASS();
}

static void Port_SetPinDirection_InvalidPin_DetError() {
    TEST_START("Port_SetPinDirection_InvalidPin_DetError");
    SetUp();
    
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_det_reset(); // Reset to focus on this test
    
    // Act - Use invalid pin not in configuration
    Port_SetPinDirection(PORT_PIN_ID(PORT_B, 5), PORT_PIN_OUT);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_DIRECTION, PORT_E_PARAM_PIN));
    
    TEST_PASS();
}

static void Port_SetPinDirection_DirectionNotChangeable_DetError() {
    TEST_START("Port_SetPinDirection_DirectionNotChangeable_DetError");
    SetUp();
    
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_det_reset(); // Reset to focus on this test
    
    // Act - Try to change direction of pin that's not changeable (PORT_A, 0)
    Port_SetPinDirection(PORT_PIN_ID(PORT_A, 0), PORT_PIN_OUT);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_DIRECTION, PORT_E_DIRECTION_UNCHANGEABLE));
    
    TEST_PASS();
}

static void Port_SetPinDirection_ValidChangeablePin_Success() {
    TEST_START("Port_SetPinDirection_ValidChangeablePin_Success");
    SetUp();
    
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_hal_reset(); // Reset to focus on this API call
    
    // Act - Change direction of changeable pin (PORT_G, 13)
    Port_SetPinDirection(PORT_PIN_ID(PORT_G, 13), PORT_PIN_IN);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.hal_gpio_init_call_count);
    EXPECT_EQ(GPIO_MODE_INPUT, mock_hal_state.last_gpio_init_struct.Mode);
    EXPECT_PTR_EQ(GPIOG, mock_hal_state.last_gpio_port);
    
    TEST_PASS();
}

/* ================================ [ PORT_REFRESHPORTDIRECTION TESTS ] ======================== */

static void Port_RefreshPortDirection_UninitializedModule_DetError() {
    TEST_START("Port_RefreshPortDirection_UninitializedModule_DetError");
    SetUp();
    
    // Act
    Port_RefreshPortDirection();
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_REFRESH_PORT_DIRECTION, PORT_E_UNINIT));
    
    TEST_PASS();
}

static void Port_RefreshPortDirection_OnlyRefreshesNonChangeablePins() {
    TEST_START("Port_RefreshPortDirection_OnlyRefreshesNonChangeablePins");
    SetUp();
    
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_hal_reset(); // Reset to focus on this API call
    
    // Act
    Port_RefreshPortDirection();
    
    // Assert - Should only refresh 1 pin (the non-changeable one)
    EXPECT_EQ(1, mock_hal_state.hal_gpio_init_call_count);
    EXPECT_PTR_EQ(GPIOA, mock_hal_state.last_gpio_port); // Should be PORT_A pin
    
    TEST_PASS();
}

/* ================================ [ PORT_SETPINMODE TESTS ] =================================== */

static void Port_SetPinMode_UninitializedModule_DetError() {
    TEST_START("Port_SetPinMode_UninitializedModule_DetError");
    SetUp();
    
    // Act
    Port_SetPinMode(PORT_PIN_ID(PORT_G, 13), PORT_PIN_MODE_CAN);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_MODE, PORT_E_UNINIT));
    
    TEST_PASS();
}

static void Port_SetPinMode_InvalidPin_DetError() {
    TEST_START("Port_SetPinMode_InvalidPin_DetError");
    SetUp();
    
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_det_reset(); // Reset to focus on this test
    
    // Act - Use invalid pin not in configuration
    Port_SetPinMode(PORT_PIN_ID(PORT_B, 5), PORT_PIN_MODE_CAN);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_MODE, PORT_E_PARAM_PIN));
    
    TEST_PASS();
}

static void Port_SetPinMode_InvalidMode_DetError() {
    TEST_START("Port_SetPinMode_InvalidMode_DetError");
    SetUp();
    
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_det_reset(); // Reset to focus on this test
    
    // Act - Use invalid mode (greater than PORT_PIN_MODE_ADC)
    Port_SetPinMode(PORT_PIN_ID(PORT_G, 13), 255);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_MODE, PORT_E_PARAM_INVALID_MODE));
    
    TEST_PASS();
}

static void Port_SetPinMode_ModeNotChangeable_DetError() {
    TEST_START("Port_SetPinMode_ModeNotChangeable_DetError");
    SetUp();
    
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_det_reset(); // Reset to focus on this test
    
    // Act - Try to change mode of pin that's not mode changeable (PORT_A, 0)
    Port_SetPinMode(PORT_PIN_ID(PORT_A, 0), PORT_PIN_MODE_CAN);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_MODE, PORT_E_MODE_UNCHANGEABLE));
    
    TEST_PASS();
}

static void Port_SetPinMode_ValidChangeablePin_Success() {
    TEST_START("Port_SetPinMode_ValidChangeablePin_Success");
    SetUp();
    
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_hal_reset(); // Reset to focus on this API call
    
    // Act - Change mode of changeable pin (PORT_G, 13)
    Port_SetPinMode(PORT_PIN_ID(PORT_G, 13), PORT_PIN_MODE_CAN);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.hal_gpio_init_call_count);
    EXPECT_EQ(GPIO_MODE_AF_PP, mock_hal_state.last_gpio_init_struct.Mode);
    EXPECT_EQ(GPIO_AF9_CAN1, mock_hal_state.last_gpio_init_struct.Alternate);
    EXPECT_PTR_EQ(GPIOG, mock_hal_state.last_gpio_port);
    
    TEST_PASS();
}

/* ================================ [ PORT_GETVERSIONINFO TESTS ] =============================== */

static void Port_GetVersionInfo_NullPointer_DetError() {
    TEST_START("Port_GetVersionInfo_NullPointer_DetError");
    SetUp();
    
    // Act
    Port_GetVersionInfo(NULL);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_GET_VERSION_INFO, PORT_E_PARAM_POINTER));
    
    TEST_PASS();
}

static void Port_GetVersionInfo_ValidPointer_Success() {
    TEST_START("Port_GetVersionInfo_ValidPointer_Success");
    SetUp();
    
    // Arrange
    Std_VersionInfoType versionInfo;
    
    // Act
    Port_GetVersionInfo(&versionInfo);
    
    // Assert
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
    EXPECT_EQ(PORT_VENDOR_ID, versionInfo.vendorID);
    EXPECT_EQ(PORT_MODULE_ID, versionInfo.moduleID);
    EXPECT_EQ(PORT_SW_MAJOR_VERSION, versionInfo.sw_major_version);
    EXPECT_EQ(PORT_SW_MINOR_VERSION, versionInfo.sw_minor_version);
    EXPECT_EQ(PORT_SW_PATCH_VERSION, versionInfo.sw_patch_version);
    
    TEST_PASS();
}

/* ================================ [ CONFIGURATION TESTS ] ==================================== */

static void Port_Config_PinMacros_CorrectValues() {
    TEST_START("Port_Config_PinMacros_CorrectValues");
    SetUp();
    
    // Test pin ID creation and extraction macros
    uint16_t pinId = PORT_PIN_ID(PORT_G, 13);
    
    EXPECT_EQ(PORT_G, PORT_GET_PORT_ID(pinId));
    EXPECT_EQ(13, PORT_GET_PIN_ID(pinId));
    
    TEST_PASS();
}

static void Port_Config_CANPinConfiguration() {
    TEST_START("Port_Config_CANPinConfiguration");
    SetUp();
    
    // Arrange
    static Port_PinConfigType canPinConfigs[] = {
        {
            .pinId = PORT_PIN_ID(PORT_A, 11),
            .pinMode = PORT_PIN_MODE_CAN,
            .pinDirection = PORT_PIN_IN,
            .pinPull = PORT_PIN_PULL_UP,
            .pinSpeed = PORT_PIN_SPEED_HIGH,
            .pinLevel = PORT_PIN_LEVEL_HIGH,
            .isDirectionChangeable = FALSE,
            .isModeChangeable = FALSE
        }
    };
    
    static Port_ConfigType canConfig = {
        .portPinConfigs = canPinConfigs,
        .numOfPortPins = 1
    };
    
    // Act
    Port_Init(&canConfig);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.hal_gpio_init_call_count);
    EXPECT_EQ(GPIO_MODE_AF_PP, mock_hal_state.last_gpio_init_struct.Mode);
    EXPECT_EQ(GPIO_PULLUP, mock_hal_state.last_gpio_init_struct.Pull);
    EXPECT_EQ(GPIO_SPEED_FREQ_HIGH, mock_hal_state.last_gpio_init_struct.Speed);
    EXPECT_EQ(GPIO_AF9_CAN1, mock_hal_state.last_gpio_init_struct.Alternate);
    
    TEST_PASS();
}

static void Port_Config_UARTPinConfiguration() {
    TEST_START("Port_Config_UARTPinConfiguration");
    SetUp();
    
    // Arrange
    static Port_PinConfigType uartPinConfigs[] = {
        {
            .pinId = PORT_PIN_ID(PORT_A, 9),
            .pinMode = PORT_PIN_MODE_UART,
            .pinDirection = PORT_PIN_OUT,
            .pinPull = PORT_PIN_PULL_UP,
            .pinSpeed = PORT_PIN_SPEED_HIGH,
            .pinLevel = PORT_PIN_LEVEL_HIGH,
            .isDirectionChangeable = FALSE,
            .isModeChangeable = FALSE
        }
    };
    
    static Port_ConfigType uartConfig = {
        .portPinConfigs = uartPinConfigs,
        .numOfPortPins = 1
    };
    
    // Act
    Port_Init(&uartConfig);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.hal_gpio_init_call_count);
    EXPECT_EQ(GPIO_MODE_AF_PP, mock_hal_state.last_gpio_init_struct.Mode);
    EXPECT_EQ(GPIO_PULLUP, mock_hal_state.last_gpio_init_struct.Pull);
    EXPECT_EQ(GPIO_SPEED_FREQ_HIGH, mock_hal_state.last_gpio_init_struct.Speed);
    EXPECT_EQ(GPIO_AF7_USART1, mock_hal_state.last_gpio_init_struct.Alternate);
    
    TEST_PASS();
}

/* ================================ [ MAIN ] ================================================= */

int main() {
    printf("=====================================================\n");
    printf("STM32F4 PORT Module Comprehensive Tests (Simple)\n");
    printf("=====================================================\n\n");
    
    // Run all tests
    // PORT_INIT tests
    Port_Init_ValidConfig_Success();
    Port_Init_NullPointer_DetError();
    Port_Init_ConfiguresClocks();
    Port_Init_ConfiguresPinsCorrectly();
    
    // PORT_SETPINDIRECTION tests
    Port_SetPinDirection_UninitializedModule_DetError();
    Port_SetPinDirection_InvalidPin_DetError();
    Port_SetPinDirection_DirectionNotChangeable_DetError();
    Port_SetPinDirection_ValidChangeablePin_Success();
    
    // PORT_REFRESHPORTDIRECTION tests
    Port_RefreshPortDirection_UninitializedModule_DetError();
    Port_RefreshPortDirection_OnlyRefreshesNonChangeablePins();
    
    // PORT_SETPINMODE tests
    Port_SetPinMode_UninitializedModule_DetError();
    Port_SetPinMode_InvalidPin_DetError();
    Port_SetPinMode_InvalidMode_DetError();
    Port_SetPinMode_ModeNotChangeable_DetError();
    Port_SetPinMode_ValidChangeablePin_Success();
    
    // PORT_GETVERSIONINFO tests
    Port_GetVersionInfo_NullPointer_DetError();
    Port_GetVersionInfo_ValidPointer_Success();
    
    // Configuration tests
    Port_Config_PinMacros_CorrectValues();
    Port_Config_CANPinConfiguration();
    Port_Config_UARTPinConfiguration();
    
    // Print summary
    printf("\n=====================================================\n");
    printf("Test Summary:\n");
    printf("Total:  %d\n", total_tests);
    printf("Passed: %d\n", passed_tests);
    printf("Failed: %d\n", failed_tests);
    printf("Success Rate: %.1f%%\n", (total_tests > 0) ? (passed_tests * 100.0) / total_tests : 0.0);
    printf("=====================================================\n");
    
    return (failed_tests == 0) ? 0 : 1;
}
