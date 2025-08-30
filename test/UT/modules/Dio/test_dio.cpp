/**
 * Dio Module Unit Tests
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Unit tests for AUTOSAR Dio Driver using Google Test framework
 */

#include <gtest/gtest.h>
#include <gmock/gmock.h>

/* Mock includes before real includes */
#include "../../common/mocks/mock_stm32f4_hal.h"
#include "../../common/mocks/mock_det.h"

/* Define to avoid real HAL inclusion */
#define STM32F4_HAL_H

/* Include Dio module under test */
extern "C" {
    #include "Dio.h"
    /* Dio.c will be linked separately by Makefile */
}

using ::testing::_;
using ::testing::Return;
using ::testing::StrictMock;

/* ================================ [ TEST FIXTURE ] ============================================ */
class DioTest : public ::testing::Test {
protected:
    void SetUp() override {
        /* Reset all mock states before each test */
        mock_hal_reset();
        mock_det_reset();
    }
    
    void TearDown() override {
        /* Clean up after each test */
    }
};

/* ================================ [ DIO_READCHANNEL TESTS ] =================================== */

TEST_F(DioTest, Dio_ReadChannel_ValidChannel_ReturnsValue) {
    // Arrange
    Dio_ChannelType channel = DIO_CHANNEL_ID(DIO_PORT_A, 0);
    
    // Mock HAL to return HIGH
    mock_hal_gpio_read_pin_return_value = GPIO_PIN_SET;
    
    // Act
    Dio_LevelType result = Dio_ReadChannel(channel);
    
    // Assert
    EXPECT_EQ(STD_HIGH, result);
    EXPECT_EQ(1, mock_hal_state.hal_gpio_read_pin_call_count);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

TEST_F(DioTest, Dio_ReadChannel_InvalidChannel_DetError) {
    // Act
    Dio_LevelType result = Dio_ReadChannel(0xFFFF); // Invalid channel
    
    // Assert
    EXPECT_EQ(STD_LOW, result); // Should return default value
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_DIO, DIO_SID_READ_CHANNEL, DIO_E_PARAM_INVALID_CHANNEL_ID));
}

/* ================================ [ DIO_WRITECHANNEL TESTS ] ================================== */

TEST_F(DioTest, Dio_WriteChannel_ValidChannel_Success) {
    // Arrange
    Dio_ChannelType channel = DIO_CHANNEL_ID(DIO_PORT_A, 1);
    Dio_LevelType level = STD_HIGH;
    
    // Act
    Dio_WriteChannel(channel, level);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.hal_gpio_write_pin_call_count);
    EXPECT_EQ(GPIOA, mock_hal_state.last_gpio_port);
    EXPECT_EQ(GPIO_PIN_1, mock_hal_state.last_gpio_pin);
    EXPECT_EQ(GPIO_PIN_SET, mock_hal_state.last_gpio_pin_state);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

TEST_F(DioTest, Dio_WriteChannel_InvalidChannel_DetError) {
    // Act
    Dio_WriteChannel(0xFFFF, STD_HIGH); // Invalid channel
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_DIO, DIO_SID_WRITE_CHANNEL, DIO_E_PARAM_INVALID_CHANNEL_ID));
    EXPECT_EQ(0, mock_hal_state.hal_gpio_write_pin_call_count);
}

/* ================================ [ DIO_READPORT TESTS ] ====================================== */

TEST_F(DioTest, Dio_ReadPort_ValidPort_ReturnsValue) {
    // Arrange
    Dio_PortType port = DIO_PORT_A;
    
    // Mock HAL to return specific value
    mock_hal_gpio_read_port_return_value = 0x1234;
    
    // Act
    Dio_PortLevelType result = Dio_ReadPort(port);
    
    // Assert
    EXPECT_EQ(0x1234, result);
    EXPECT_EQ(1, mock_hal_state.hal_gpio_read_port_call_count);
    EXPECT_EQ(GPIOA, mock_hal_state.last_gpio_port);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

TEST_F(DioTest, Dio_ReadPort_InvalidPort_DetError) {
    // Act
    Dio_PortLevelType result = Dio_ReadPort(0xFF); // Invalid port
    
    // Assert
    EXPECT_EQ(0, result); // Should return default value
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_DIO, DIO_SID_READ_PORT, DIO_E_PARAM_INVALID_PORT_ID));
}

/* ================================ [ DIO_WRITEPORT TESTS ] ===================================== */

TEST_F(DioTest, Dio_WritePort_ValidPort_Success) {
    // Arrange
    Dio_PortType port = DIO_PORT_B;
    Dio_PortLevelType level = 0xABCD;
    
    // Act
    Dio_WritePort(port, level);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.hal_gpio_write_port_call_count);
    EXPECT_EQ(GPIOB, mock_hal_state.last_gpio_port);
    EXPECT_EQ(0xABCD, mock_hal_state.last_gpio_port_value);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

TEST_F(DioTest, Dio_WritePort_InvalidPort_DetError) {
    // Act
    Dio_WritePort(0xFF, 0x1234); // Invalid port
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_DIO, DIO_SID_WRITE_PORT, DIO_E_PARAM_INVALID_PORT_ID));
    EXPECT_EQ(0, mock_hal_state.hal_gpio_write_port_call_count);
}

/* ================================ [ DIO_READCHANNELGROUP TESTS ] ============================== */

TEST_F(DioTest, Dio_ReadChannelGroup_ValidGroup_ReturnsValue) {
    // Arrange
    Dio_ChannelGroupType channelGroup = {
        .mask = 0x00F0,        // Pins 4-7
        .offset = 4,           // Start at bit 4
        .port = DIO_PORT_C
    };
    
    // Mock HAL to return specific value
    mock_hal_gpio_read_port_return_value = 0x12F0; // Pins 4-7 = 0xF
    
    // Act
    Dio_PortLevelType result = Dio_ReadChannelGroup(&channelGroup);
    
    // Assert
    EXPECT_EQ(0x0F, result); // Extracted and shifted value
    EXPECT_EQ(1, mock_hal_state.hal_gpio_read_port_call_count);
    EXPECT_EQ(GPIOC, mock_hal_state.last_gpio_port);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

TEST_F(DioTest, Dio_ReadChannelGroup_NullPointer_DetError) {
    // Act
    Dio_PortLevelType result = Dio_ReadChannelGroup(NULL);
    
    // Assert
    EXPECT_EQ(0, result);
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_DIO, DIO_SID_READ_CHANNEL_GROUP, DIO_E_PARAM_POINTER));
}

/* ================================ [ DIO_WRITECHANNELGROUP TESTS ] ============================= */

TEST_F(DioTest, Dio_WriteChannelGroup_ValidGroup_Success) {
    // Arrange
    Dio_ChannelGroupType channelGroup = {
        .mask = 0x0F00,        // Pins 8-11
        .offset = 8,           // Start at bit 8
        .port = DIO_PORT_D
    };
    Dio_PortLevelType level = 0x0A;   // Value to write
    
    // Mock current port value
    mock_hal_gpio_read_port_return_value = 0x1234;
    
    // Act
    Dio_WriteChannelGroup(&channelGroup, level);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.hal_gpio_read_port_call_count);  // Read current value
    EXPECT_EQ(1, mock_hal_state.hal_gpio_write_port_call_count); // Write new value
    EXPECT_EQ(GPIOD, mock_hal_state.last_gpio_port);
    
    // Expected: (0x1234 & ~0x0F00) | (0x0A << 8) = 0x1234 & 0xF0FF | 0x0A00 = 0x0234 | 0x0A00 = 0x0A34
    EXPECT_EQ(0x0A34, mock_hal_state.last_gpio_port_value);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

TEST_F(DioTest, Dio_WriteChannelGroup_NullPointer_DetError) {
    // Act
    Dio_WriteChannelGroup(NULL, 0x5A);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_DIO, DIO_SID_WRITE_CHANNEL_GROUP, DIO_E_PARAM_POINTER));
    EXPECT_EQ(0, mock_hal_state.hal_gpio_write_port_call_count);
}

/* ================================ [ DIO_FLIPCHANNEL TESTS ] =================================== */

TEST_F(DioTest, Dio_FlipChannel_ValidChannel_ReturnsFlippedValue) {
    // Arrange
    Dio_ChannelType channel = DIO_CHANNEL_ID(DIO_PORT_E, 5);
    
    // Mock current pin state as LOW
    mock_hal_gpio_read_pin_return_value = GPIO_PIN_RESET;
    
    // Act
    Dio_LevelType result = Dio_FlipChannel(channel);
    
    // Assert
    EXPECT_EQ(STD_HIGH, result); // Should return new state (flipped)
    EXPECT_EQ(1, mock_hal_state.hal_gpio_read_pin_call_count);
    EXPECT_EQ(1, mock_hal_state.hal_gpio_toggle_pin_call_count);
    EXPECT_EQ(GPIOE, mock_hal_state.last_gpio_port);
    EXPECT_EQ(GPIO_PIN_5, mock_hal_state.last_gpio_pin);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

TEST_F(DioTest, Dio_FlipChannel_InvalidChannel_DetError) {
    // Act
    Dio_LevelType result = Dio_FlipChannel(0xFFFF); // Invalid channel
    
    // Assert
    EXPECT_EQ(STD_LOW, result); // Should return default value
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_DIO, DIO_SID_FLIP_CHANNEL, DIO_E_PARAM_INVALID_CHANNEL_ID));
    EXPECT_EQ(0, mock_hal_state.hal_gpio_toggle_pin_call_count);
}

/* ================================ [ DIO_GETVERSIONINFO TESTS ] =============================== */

TEST_F(DioTest, Dio_GetVersionInfo_NullPointer_DetError) {
    // Act
    Dio_GetVersionInfo(NULL);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_DIO, DIO_SID_GET_VERSION_INFO, DIO_E_PARAM_POINTER));
}

TEST_F(DioTest, Dio_GetVersionInfo_ValidPointer_Success) {
    // Arrange
    Std_VersionInfoType versionInfo;
    
    // Act
    Dio_GetVersionInfo(&versionInfo);
    
    // Assert
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
    EXPECT_EQ(DIO_VENDOR_ID, versionInfo.vendorID);
    EXPECT_EQ(DIO_MODULE_ID, versionInfo.moduleID);
    EXPECT_EQ(DIO_SW_MAJOR_VERSION, versionInfo.sw_major_version);
    EXPECT_EQ(DIO_SW_MINOR_VERSION, versionInfo.sw_minor_version);
    EXPECT_EQ(DIO_SW_PATCH_VERSION, versionInfo.sw_patch_version);
}

/* ================================ [ CONFIGURATION TESTS ] ==================================== */

TEST_F(DioTest, Dio_Config_ChannelMacros_CorrectValues) {
    // Test channel ID creation and extraction macros
    Dio_ChannelType channelId = DIO_CHANNEL_ID(DIO_PORT_F, 12);
    
    EXPECT_EQ(DIO_PORT_F, DIO_GET_PORT_ID(channelId));
    EXPECT_EQ(12, DIO_GET_PIN_ID(channelId));
}

TEST_F(DioTest, Dio_Config_AllPorts_ValidAccess) {
    // Test that all defined ports can be accessed
    Dio_PortLevelType result;
    
    // Test all valid ports
    mock_hal_gpio_read_port_return_value = 0x1234;
    
    result = Dio_ReadPort(DIO_PORT_A);
    EXPECT_EQ(0x1234, result);
    
    result = Dio_ReadPort(DIO_PORT_B);
    EXPECT_EQ(0x1234, result);
    
    result = Dio_ReadPort(DIO_PORT_C);
    EXPECT_EQ(0x1234, result);
    
    // Should have 3 successful reads, no errors
    EXPECT_EQ(3, mock_hal_state.hal_gpio_read_port_call_count);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}
