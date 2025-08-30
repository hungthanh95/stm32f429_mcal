/**
 * Simple Port Test - No Google Test Dependencies
 * Copyright (C) 2025 STM32F4 Implementation
 */

#include <stdio.h>
#include <assert.h>
#include <string.h>

/* Mock includes before real includes */
#include "../../common/mocks/mock_stm32f4_hal.h"
#include "../../common/mocks/mock_det.h"

/* Include Port module under test */
extern "C" {
    #include "Port.h"
}

/* Simple test framework */
int total_tests = 0;
int passed_tests = 0;
int failed_tests = 0;

#define TEST_START(name) \
    do { \
        printf("Running test: %s ... ", name); \
        total_tests++; \
    } while(0)

#define TEST_PASS() \
    do { \
        printf("PASSED\n"); \
        passed_tests++; \
    } while(0)

#define TEST_FAIL(msg) \
    do { \
        printf("FAILED: %s\n", msg); \
        failed_tests++; \
    } while(0)

#define ASSERT_EQ(expected, actual) \
    do { \
        if ((expected) != (actual)) { \
            char msg[256]; \
            sprintf(msg, "Expected %d, got %d", (int)(expected), (int)(actual)); \
            TEST_FAIL(msg); \
            return; \
        } \
    } while(0)

/* Note: Do NOT shadow Port.c's internal static portStatus.
 * Tests should rely on module's initial state or provide
 * explicit reset helpers if needed. */

/* Helper function to create a basic valid configuration */
Port_ConfigType* CreateValidConfig() {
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
        }
    };
    
    static Port_ConfigType config = {
        .portPinConfigs = pinConfigs,
        .numOfPortPins = 1
    };
    
    return &config;
}

/* Test functions */
void test_port_init_valid_config() {
    TEST_START("Port_Init_ValidConfig");
    
    // Reset mocks
    mock_hal_reset();
    mock_det_reset();
    /* Module is uninitialized by default here */
    
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    
    // Act
    Port_Init(config);
    
    // Assert
    ASSERT_EQ(0, mock_det_state.det_report_error_call_count);
    
    TEST_PASS();
}

void test_port_init_null_pointer() {
    TEST_START("Port_Init_NullPointer");
    
    // Reset mocks
    mock_hal_reset();
    mock_det_reset();
    /* Module is uninitialized by default here */
    
    // Act
    Port_Init(NULL);
    
    // Assert
    ASSERT_EQ(1, mock_det_state.det_report_error_call_count);
    
    TEST_PASS();
}

void test_port_set_pin_direction_uninit() {
    TEST_START("Port_SetPinDirection_Uninit");
    
    // Reset mocks
    mock_hal_reset();
    mock_det_reset();
    /* Ensure driver is uninitialized for this test by running it before any init */
    
    // Act
    Port_SetPinDirection(PORT_PIN_ID(PORT_G, 13), PORT_PIN_OUT);
    
    // Assert
    ASSERT_EQ(1, mock_det_state.det_report_error_call_count);
    
    TEST_PASS();
}

void test_port_get_version_info_valid() {
    TEST_START("Port_GetVersionInfo_Valid");
    
    // Reset mocks
    mock_hal_reset();
    mock_det_reset();
    
    // Arrange
    Std_VersionInfoType versionInfo;
    
    // Act
    Port_GetVersionInfo(&versionInfo);
    
    // Assert
    ASSERT_EQ(0, mock_det_state.det_report_error_call_count);
    ASSERT_EQ(PORT_VENDOR_ID, versionInfo.vendorID);
    ASSERT_EQ(PORT_MODULE_ID, versionInfo.moduleID);
    
    TEST_PASS();
}

void test_port_get_version_info_null() {
    TEST_START("Port_GetVersionInfo_Null");
    
    // Reset mocks
    mock_hal_reset();
    mock_det_reset();
    
    // Act
    Port_GetVersionInfo(NULL);
    
    // Assert
    ASSERT_EQ(1, mock_det_state.det_report_error_call_count);
    
    TEST_PASS();
}

int main() {
    printf("=================================\n");
    printf("STM32F4 PORT Module Simple Tests\n");
    printf("=================================\n\n");
    
    // Run all tests (uninit test first to keep module state clean)
    test_port_set_pin_direction_uninit();
    test_port_init_null_pointer();
    test_port_init_valid_config();
    test_port_get_version_info_valid();
    test_port_get_version_info_null();
    
    // Print summary
    printf("\n=================================\n");
    printf("Test Summary:\n");
    printf("Total:  %d\n", total_tests);
    printf("Passed: %d\n", passed_tests);
    printf("Failed: %d\n", failed_tests);
    printf("Success Rate: %.1f%%\n", (passed_tests * 100.0) / total_tests);
    printf("=================================\n");
    
    return (failed_tests == 0) ? 0 : 1;
}
