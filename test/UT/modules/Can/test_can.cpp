/**
 * Can Module Unit Tests
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Unit tests for AUTOSAR Can Driver using Google Test framework
 */

#include <gtest/gtest.h>
#include <gmock/gmock.h>

/* Mock includes before real includes */
#include "../../common/mocks/mock_stm32f4_hal.h"
#include "../../common/mocks/mock_det.h"

/* Define to avoid real HAL inclusion */
#define STM32F4_HAL_H

/* Include Can module under test */
extern "C" {
    #include "Can.h"
    /* Can.c will be linked separately by Makefile */
}

using ::testing::_;
using ::testing::Return;
using ::testing::StrictMock;

/* Global variables needed by Can module */
Can_StatusType canStatus = CAN_UNINIT;

/* ================================ [ TEST FIXTURE ] ============================================ */
class CanTest : public ::testing::Test {
protected:
    void SetUp() override {
        /* Reset all mock states before each test */
        mock_hal_reset();
        mock_det_reset();
        
        /* Reset Can module state */
        canStatus = CAN_UNINIT;
    }
    
    void TearDown() override {
        /* Clean up after each test */
    }
    
    /* Helper function to create a basic valid configuration */
    Can_ConfigType* CreateValidConfig() {
        static Can_ControllerConfigType controllerConfigs[] = {
            {
                .canControllerId = 0,
                .canControllerActivation = TRUE,
                .canControllerBaudRate = 500,  // 500 kbps
                .canControllerPropSeg = 6,
                .canControllerSeg1 = 7,
                .canControllerSeg2 = 2,
                .canControllerSyncJumpWidth = 1
            }
        };
        
        static Can_ConfigType config = {
            .canControllerConfigs = controllerConfigs,
            .numOfCanControllers = 1
        };
        
        return &config;
    }
};

/* ================================ [ CAN_INIT TESTS ] ========================================== */

TEST_F(CanTest, Can_Init_ValidConfig_Success) {
    // Arrange
    Can_ConfigType* config = CreateValidConfig();
    
    // Act
    Can_Init(config);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.can_init_call_count);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

TEST_F(CanTest, Can_Init_NullPointer_DetError) {
    // Act
    Can_Init(NULL);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_CAN, CAN_SID_INIT, CAN_E_PARAM_POINTER));
    EXPECT_EQ(0, mock_hal_state.can_init_call_count);
}

/* ================================ [ CAN_SETCONTROLLERMODE TESTS ] ============================ */

TEST_F(CanTest, Can_SetControllerMode_UninitializedModule_DetError) {
    // Act
    Can_SetControllerMode(0, CAN_CS_STARTED);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_CAN, CAN_SID_SET_CONTROLLER_MODE, CAN_E_UNINIT));
}

TEST_F(CanTest, Can_SetControllerMode_InvalidController_DetError) {
    // Arrange
    Can_ConfigType* config = CreateValidConfig();
    Can_Init(config);
    mock_det_reset();
    
    // Act - Use invalid controller ID
    Can_SetControllerMode(255, CAN_CS_STARTED);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_CAN, CAN_SID_SET_CONTROLLER_MODE, CAN_E_PARAM_CONTROLLER));
}

TEST_F(CanTest, Can_SetControllerMode_ValidController_Success) {
    // Arrange
    Can_ConfigType* config = CreateValidConfig();
    Can_Init(config);
    mock_hal_reset();
    
    // Act
    Can_ReturnType result = Can_SetControllerMode(0, CAN_CS_STARTED);
    
    // Assert
    EXPECT_EQ(CAN_OK, result);
    EXPECT_EQ(1, mock_hal_state.can_set_mode_call_count);
}

/* ================================ [ CAN_WRITE TESTS ] ========================================= */

TEST_F(CanTest, Can_Write_UninitializedModule_DetError) {
    // Arrange
    Can_PduType pduInfo = {
        .length = 8,
        .id = 0x123,
        .sdu = (uint8*)"\x01\x02\x03\x04\x05\x06\x07\x08"
    };
    
    // Act
    Can_Write(0, &pduInfo);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_CAN, CAN_SID_WRITE, CAN_E_UNINIT));
}

TEST_F(CanTest, Can_Write_NullPointer_DetError) {
    // Arrange
    Can_ConfigType* config = CreateValidConfig();
    Can_Init(config);
    Can_SetControllerMode(0, CAN_CS_STARTED);
    mock_det_reset();
    
    // Act
    Can_Write(0, NULL);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_CAN, CAN_SID_WRITE, CAN_E_PARAM_POINTER));
}

TEST_F(CanTest, Can_Write_InvalidLength_DetError) {
    // Arrange
    Can_ConfigType* config = CreateValidConfig();
    Can_Init(config);
    Can_SetControllerMode(0, CAN_CS_STARTED);
    mock_det_reset();
    
    Can_PduType pduInfo = {
        .length = 9,  // Invalid length > 8
        .id = 0x123,
        .sdu = (uint8*)"\x01\x02\x03\x04\x05\x06\x07\x08\x09"
    };
    
    // Act
    Can_Write(0, &pduInfo);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_CAN, CAN_SID_WRITE, CAN_E_PARAM_DATA_LENGTH));
}

TEST_F(CanTest, Can_Write_ValidData_Success) {
    // Arrange
    Can_ConfigType* config = CreateValidConfig();
    Can_Init(config);
    Can_SetControllerMode(0, CAN_CS_STARTED);
    mock_hal_reset();
    
    Can_PduType pduInfo = {
        .length = 8,
        .id = 0x123,
        .sdu = (uint8*)"\x01\x02\x03\x04\x05\x06\x07\x08"
    };
    
    // Act
    Can_ReturnType result = Can_Write(0, &pduInfo);
    
    // Assert
    EXPECT_EQ(CAN_OK, result);
    EXPECT_EQ(1, mock_hal_state.can_transmit_call_count);
}

/* ================================ [ CAN_GETVERSIONINFO TESTS ] =============================== */

TEST_F(CanTest, Can_GetVersionInfo_NullPointer_DetError) {
    // Act
    Can_GetVersionInfo(NULL);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_CAN, CAN_SID_GET_VERSION_INFO, CAN_E_PARAM_POINTER));
}

TEST_F(CanTest, Can_GetVersionInfo_ValidPointer_Success) {
    // Arrange
    Std_VersionInfoType versionInfo;
    
    // Act
    Can_GetVersionInfo(&versionInfo);
    
    // Assert
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
    EXPECT_EQ(CAN_VENDOR_ID, versionInfo.vendorID);
    EXPECT_EQ(CAN_MODULE_ID, versionInfo.moduleID);
    EXPECT_EQ(CAN_SW_MAJOR_VERSION, versionInfo.sw_major_version);
    EXPECT_EQ(CAN_SW_MINOR_VERSION, versionInfo.sw_minor_version);
    EXPECT_EQ(CAN_SW_PATCH_VERSION, versionInfo.sw_patch_version);
}

/* ================================ [ CONFIGURATION TESTS ] ==================================== */

TEST_F(CanTest, Can_Config_BaudRateCalculation) {
    // Test baud rate calculation and timing parameters
    Can_ConfigType* config = CreateValidConfig();
    
    // Act
    Can_Init(config);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.can_init_call_count);
    // Additional assertions for timing parameters can be added here
}

TEST_F(CanTest, Can_Config_MultipleControllers) {
    // Arrange
    static Can_ControllerConfigType multiControllerConfigs[] = {
        {
            .canControllerId = 0,
            .canControllerActivation = TRUE,
            .canControllerBaudRate = 500,
            .canControllerPropSeg = 6,
            .canControllerSeg1 = 7,
            .canControllerSeg2 = 2,
            .canControllerSyncJumpWidth = 1
        },
        {
            .canControllerId = 1,
            .canControllerActivation = TRUE,
            .canControllerBaudRate = 250,
            .canControllerPropSeg = 6,
            .canControllerSeg1 = 13,
            .canControllerSeg2 = 2,
            .canControllerSyncJumpWidth = 1
        }
    };
    
    static Can_ConfigType multiConfig = {
        .canControllerConfigs = multiControllerConfigs,
        .numOfCanControllers = 2
    };
    
    // Act
    Can_Init(&multiConfig);
    
    // Assert
    EXPECT_EQ(2, mock_hal_state.can_init_call_count);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}
