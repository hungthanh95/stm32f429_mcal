/**
 * Port Module Unit Tests
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Unit tests for AUTOSAR Port Driver using Google Test framework
 */

#include <gtest/gtest.h>
#include <gmock/gmock.h>

/* Mock includes before real includes */
#include "../../common/mocks/mock_stm32f4_hal.h"
#include "../../common/mocks/mock_det.h"

/* Include Port module under test */
extern "C" {
    #include "Port.h"
    /* Port.c will be linked separately by CMake */
}

using ::testing::_;
using ::testing::Return;
using ::testing::StrictMock;

/* Global variables needed by Port module */
Port_StatusType portStatus = PORT_UNINIT;

/* ================================ [ TEST FIXTURE ] ============================================ */
class PortTest : public ::testing::Test {
protected:
    void SetUp() override {
        /* Reset all mock states before each test */
        mock_hal_reset();
        mock_det_reset();
        
        /* Reset Port module state */
        portStatus = PORT_UNINIT;
    }
    
    void TearDown() override {
        /* Clean up after each test */
    }
    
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
};

/* ================================ [ PORT_INIT TESTS ] ========================================= */

TEST_F(PortTest, Port_Init_ValidConfig_Success) {
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    
    // Act
    Port_Init(config);
    
    // Assert
    EXPECT_EQ(9, mock_hal_state.rcc_clock_enable_call_count); // All GPIO clocks enabled
    EXPECT_EQ(2, mock_hal_state.hal_gpio_init_call_count);    // 2 pins configured
    EXPECT_EQ(1, mock_hal_state.hal_gpio_write_pin_call_count); // 1 output pin set
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count); // No errors
}

TEST_F(PortTest, Port_Init_NullPointer_DetError) {
    // Act
    Port_Init(NULL);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_INIT, PORT_E_PARAM_POINTER));
    EXPECT_EQ(0, mock_hal_state.hal_gpio_init_call_count); // No GPIO init should occur
}

TEST_F(PortTest, Port_Init_ConfiguresClocks) {
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    
    // Act
    Port_Init(config);
    
    // Assert - All 9 GPIO clocks should be enabled
    EXPECT_EQ(9, mock_hal_state.rcc_clock_enable_call_count);
}

TEST_F(PortTest, Port_Init_ConfiguresPinsCorrectly) {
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
}

/* ================================ [ PORT_SETPINDIRECTION TESTS ] ============================= */

TEST_F(PortTest, Port_SetPinDirection_UninitializedModule_DetError) {
    // Act
    Port_SetPinDirection(PORT_PIN_ID(PORT_G, 13), PORT_PIN_OUT);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_DIRECTION, PORT_E_UNINIT));
}

TEST_F(PortTest, Port_SetPinDirection_InvalidPin_DetError) {
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_det_reset(); // Reset to focus on this test
    
    // Act - Use invalid pin not in configuration
    Port_SetPinDirection(PORT_PIN_ID(PORT_B, 5), PORT_PIN_OUT);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_DIRECTION, PORT_E_PARAM_PIN));
}

TEST_F(PortTest, Port_SetPinDirection_DirectionNotChangeable_DetError) {
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_det_reset(); // Reset to focus on this test
    
    // Act - Try to change direction of pin that's not changeable (PORT_A, 0)
    Port_SetPinDirection(PORT_PIN_ID(PORT_A, 0), PORT_PIN_OUT);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_DIRECTION, PORT_E_DIRECTION_UNCHANGEABLE));
}

TEST_F(PortTest, Port_SetPinDirection_ValidChangeablePin_Success) {
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_hal_reset(); // Reset to focus on this API call
    
    // Act - Change direction of changeable pin (PORT_G, 13)
    Port_SetPinDirection(PORT_PIN_ID(PORT_G, 13), PORT_PIN_IN);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.hal_gpio_init_call_count);
    EXPECT_EQ(GPIO_MODE_INPUT, mock_hal_state.last_gpio_init_struct.Mode);
    EXPECT_EQ(GPIOG, mock_hal_state.last_gpio_port);
}

/* ================================ [ PORT_REFRESHPORTDIRECTION TESTS ] ======================== */

TEST_F(PortTest, Port_RefreshPortDirection_UninitializedModule_DetError) {
    // Act
    Port_RefreshPortDirection();
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_REFRESH_PORT_DIRECTION, PORT_E_UNINIT));
}

TEST_F(PortTest, Port_RefreshPortDirection_OnlyRefreshesNonChangeablePins) {
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_hal_reset(); // Reset to focus on this API call
    
    // Act
    Port_RefreshPortDirection();
    
    // Assert - Should only refresh 1 pin (the non-changeable one)
    EXPECT_EQ(1, mock_hal_state.hal_gpio_init_call_count);
    EXPECT_EQ(GPIOA, mock_hal_state.last_gpio_port); // Should be PORT_A pin
}

/* ================================ [ PORT_SETPINMODE TESTS ] =================================== */

TEST_F(PortTest, Port_SetPinMode_UninitializedModule_DetError) {
    // Act
    Port_SetPinMode(PORT_PIN_ID(PORT_G, 13), PORT_PIN_MODE_CAN);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_MODE, PORT_E_UNINIT));
}

TEST_F(PortTest, Port_SetPinMode_InvalidPin_DetError) {
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_det_reset(); // Reset to focus on this test
    
    // Act - Use invalid pin not in configuration
    Port_SetPinMode(PORT_PIN_ID(PORT_B, 5), PORT_PIN_MODE_CAN);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_MODE, PORT_E_PARAM_PIN));
}

TEST_F(PortTest, Port_SetPinMode_InvalidMode_DetError) {
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_det_reset(); // Reset to focus on this test
    
    // Act - Use invalid mode (greater than PORT_PIN_MODE_ADC)
    Port_SetPinMode(PORT_PIN_ID(PORT_G, 13), 255);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_MODE, PORT_E_PARAM_INVALID_MODE));
}

TEST_F(PortTest, Port_SetPinMode_ModeNotChangeable_DetError) {
    // Arrange
    Port_ConfigType* config = CreateValidConfig();
    Port_Init(config);
    mock_det_reset(); // Reset to focus on this test
    
    // Act - Try to change mode of pin that's not mode changeable (PORT_A, 0)
    Port_SetPinMode(PORT_PIN_ID(PORT_A, 0), PORT_PIN_MODE_CAN);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_SET_PIN_MODE, PORT_E_MODE_UNCHANGEABLE));
}

TEST_F(PortTest, Port_SetPinMode_ValidChangeablePin_Success) {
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
    EXPECT_EQ(GPIOG, mock_hal_state.last_gpio_port);
}

/* ================================ [ PORT_GETVERSIONINFO TESTS ] =============================== */

TEST_F(PortTest, Port_GetVersionInfo_NullPointer_DetError) {
    // Act
    Port_GetVersionInfo(NULL);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_PORT, PORT_SID_GET_VERSION_INFO, PORT_E_PARAM_POINTER));
}

TEST_F(PortTest, Port_GetVersionInfo_ValidPointer_Success) {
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
}

/* ================================ [ CONFIGURATION TESTS ] ==================================== */

TEST_F(PortTest, Port_Config_PinMacros_CorrectValues) {
    // Test pin ID creation and extraction macros
    uint16_t pinId = PORT_PIN_ID(PORT_G, 13);
    
    EXPECT_EQ(PORT_G, PORT_GET_PORT_ID(pinId));
    EXPECT_EQ(13, PORT_GET_PIN_ID(pinId));
}

TEST_F(PortTest, Port_Config_CANPinConfiguration) {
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
}

TEST_F(PortTest, Port_Config_UARTPinConfiguration) {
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
}

/* ================================ [ MAIN FUNCTION ] ========================================= */
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
