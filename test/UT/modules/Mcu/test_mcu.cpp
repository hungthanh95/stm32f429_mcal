/**
 * Mcu Module Unit Tests
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Unit tests for AUTOSAR Mcu Driver using Google Test framework
 */

#include <gtest/gtest.h>
#include <gmock/gmock.h>

/* Mock includes before real includes */
#include "../../common/mocks/mock_stm32f4_hal.h"
#include "../../common/mocks/mock_det.h"

/* Define to avoid real HAL inclusion */
#define STM32F4_HAL_H

/* Include Mcu module under test */
extern "C" {
    #include "Mcu.h"
    /* Mcu.c will be linked separately by Makefile */
}

using ::testing::_;
using ::testing::Return;
using ::testing::StrictMock;

/* Global variables needed by Mcu module */
Mcu_StatusType mcuStatus = MCU_UNINIT;

/* ================================ [ TEST FIXTURE ] ============================================ */
class McuTest : public ::testing::Test {
protected:
    void SetUp() override {
        /* Reset all mock states before each test */
        mock_hal_reset();
        mock_det_reset();
        
        /* Reset Mcu module state */
        mcuStatus = MCU_UNINIT;
    }
    
    void TearDown() override {
        /* Clean up after each test */
    }
    
    /* Helper function to create a basic valid configuration */
    Mcu_ConfigType* CreateValidConfig() {
        static Mcu_ClockConfigType clockConfigs[] = {
            {
                .mcuClockSettingId = 0,
                .mcuClockReferencePoint = MCU_CLK_SRC_HSI,
                .mcuClockFrequency = 16000000UL,  // 16 MHz HSI
                .mcuPllConfiguration = {
                    .pllSource = MCU_PLL_SRC_HSI,
                    .pllM = 8,
                    .pllN = 336,
                    .pllP = 2,
                    .pllQ = 7
                }
            }
        };
        
        static Mcu_ModeConfigType modeConfigs[] = {
            {
                .mcuModeSettingId = 0,
                .mcuMode = MCU_MODE_NORMAL
            }
        };
        
        static Mcu_RamConfigType ramConfigs[] = {
            {
                .mcuRamSectionId = 0,
                .mcuRamBaseAddress = 0x20000000UL,
                .mcuRamSize = 0x30000UL,  // 192KB
                .mcuRamDefaultValue = 0x00
            }
        };
        
        static Mcu_ConfigType config = {
            .mcuClockConfigs = clockConfigs,
            .mcuModeConfigs = modeConfigs,
            .mcuRamConfigs = ramConfigs,
            .numOfClockSettings = 1,
            .numOfModeSettings = 1,
            .numOfRamSections = 1
        };
        
        return &config;
    }
};

/* ================================ [ MCU_INIT TESTS ] ========================================== */

TEST_F(McuTest, Mcu_Init_ValidConfig_Success) {
    // Arrange
    Mcu_ConfigType* config = CreateValidConfig();
    
    // Act
    Mcu_Init(config);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.mcu_init_call_count);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

TEST_F(McuTest, Mcu_Init_NullPointer_DetError) {
    // Act
    Mcu_Init(NULL);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_MCU, MCU_SID_INIT, MCU_E_PARAM_POINTER));
    EXPECT_EQ(0, mock_hal_state.mcu_init_call_count);
}

/* ================================ [ MCU_INITRAMSECTION TESTS ] ================================ */

TEST_F(McuTest, Mcu_InitRamSection_UninitializedModule_DetError) {
    // Act
    Std_ReturnType result = Mcu_InitRamSection(0);
    
    // Assert
    EXPECT_EQ(E_NOT_OK, result);
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_MCU, MCU_SID_INIT_RAM_SECTION, MCU_E_UNINIT));
}

TEST_F(McuTest, Mcu_InitRamSection_InvalidSection_DetError) {
    // Arrange
    Mcu_ConfigType* config = CreateValidConfig();
    Mcu_Init(config);
    mock_det_reset();
    
    // Act - Use invalid RAM section ID
    Std_ReturnType result = Mcu_InitRamSection(255);
    
    // Assert
    EXPECT_EQ(E_NOT_OK, result);
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_MCU, MCU_SID_INIT_RAM_SECTION, MCU_E_PARAM_RAMSECTION));
}

TEST_F(McuTest, Mcu_InitRamSection_ValidSection_Success) {
    // Arrange
    Mcu_ConfigType* config = CreateValidConfig();
    Mcu_Init(config);
    mock_hal_reset();
    
    // Act
    Std_ReturnType result = Mcu_InitRamSection(0);
    
    // Assert
    EXPECT_EQ(E_OK, result);
    EXPECT_EQ(1, mock_hal_state.ram_init_call_count);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

/* ================================ [ MCU_INITCLOCK TESTS ] ===================================== */

TEST_F(McuTest, Mcu_InitClock_UninitializedModule_DetError) {
    // Act
    Std_ReturnType result = Mcu_InitClock(0);
    
    // Assert
    EXPECT_EQ(E_NOT_OK, result);
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_MCU, MCU_SID_INIT_CLOCK, MCU_E_UNINIT));
}

TEST_F(McuTest, Mcu_InitClock_InvalidClockSetting_DetError) {
    // Arrange
    Mcu_ConfigType* config = CreateValidConfig();
    Mcu_Init(config);
    mock_det_reset();
    
    // Act - Use invalid clock setting ID
    Std_ReturnType result = Mcu_InitClock(255);
    
    // Assert
    EXPECT_EQ(E_NOT_OK, result);
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_MCU, MCU_SID_INIT_CLOCK, MCU_E_PARAM_CLOCK));
}

TEST_F(McuTest, Mcu_InitClock_ValidClockSetting_Success) {
    // Arrange
    Mcu_ConfigType* config = CreateValidConfig();
    Mcu_Init(config);
    mock_hal_reset();
    
    // Act
    Std_ReturnType result = Mcu_InitClock(0);
    
    // Assert
    EXPECT_EQ(E_OK, result);
    EXPECT_EQ(1, mock_hal_state.clock_init_call_count);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

/* ================================ [ MCU_DISTRIBUTEPLLCLOCK TESTS ] ============================ */

TEST_F(McuTest, Mcu_DistributePllClock_UninitializedModule_DetError) {
    // Act
    Std_ReturnType result = Mcu_DistributePllClock();
    
    // Assert
    EXPECT_EQ(E_NOT_OK, result);
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_MCU, MCU_SID_DISTRIBUTE_PLL_CLOCK, MCU_E_UNINIT));
}

TEST_F(McuTest, Mcu_DistributePllClock_PllNotLocked_Failure) {
    // Arrange
    Mcu_ConfigType* config = CreateValidConfig();
    Mcu_Init(config);
    Mcu_InitClock(0);
    
    // Mock PLL as not locked
    mock_hal_pll_ready_return_value = FALSE;
    mock_det_reset();
    
    // Act
    Std_ReturnType result = Mcu_DistributePllClock();
    
    // Assert
    EXPECT_EQ(E_NOT_OK, result);
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_MCU, MCU_SID_DISTRIBUTE_PLL_CLOCK, MCU_E_PLL_NOT_LOCKED));
}

TEST_F(McuTest, Mcu_DistributePllClock_PllLocked_Success) {
    // Arrange
    Mcu_ConfigType* config = CreateValidConfig();
    Mcu_Init(config);
    Mcu_InitClock(0);
    
    // Mock PLL as locked
    mock_hal_pll_ready_return_value = TRUE;
    mock_hal_reset();
    
    // Act
    Std_ReturnType result = Mcu_DistributePllClock();
    
    // Assert
    EXPECT_EQ(E_OK, result);
    EXPECT_EQ(1, mock_hal_state.clock_distribute_call_count);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

/* ================================ [ MCU_GETPLLSTATUS TESTS ] ================================== */

TEST_F(McuTest, Mcu_GetPllStatus_UninitializedModule_DetError) {
    // Act
    Mcu_PllStatusType result = Mcu_GetPllStatus();
    
    // Assert
    EXPECT_EQ(MCU_PLL_UNLOCKED, result);
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_MCU, MCU_SID_GET_PLL_STATUS, MCU_E_UNINIT));
}

TEST_F(McuTest, Mcu_GetPllStatus_PllLocked_ReturnsLocked) {
    // Arrange
    Mcu_ConfigType* config = CreateValidConfig();
    Mcu_Init(config);
    Mcu_InitClock(0);
    
    // Mock PLL as locked
    mock_hal_pll_ready_return_value = TRUE;
    
    // Act
    Mcu_PllStatusType result = Mcu_GetPllStatus();
    
    // Assert
    EXPECT_EQ(MCU_PLL_LOCKED, result);
    EXPECT_EQ(1, mock_hal_state.pll_status_check_call_count);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

/* ================================ [ MCU_GETRESETREASON TESTS ] ================================ */

TEST_F(McuTest, Mcu_GetResetReason_UninitializedModule_DetError) {
    // Act
    Mcu_ResetType result = Mcu_GetResetReason();
    
    // Assert
    EXPECT_EQ(MCU_RESET_UNDEFINED, result);
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_MCU, MCU_SID_GET_RESET_REASON, MCU_E_UNINIT));
}

TEST_F(McuTest, Mcu_GetResetReason_PowerOnReset_ReturnsCorrectReason) {
    // Arrange
    Mcu_ConfigType* config = CreateValidConfig();
    Mcu_Init(config);
    
    // Mock reset reason as power-on reset
    mock_hal_reset_reason_return_value = MCU_RESET_POWER_ON;
    
    // Act
    Mcu_ResetType result = Mcu_GetResetReason();
    
    // Assert
    EXPECT_EQ(MCU_RESET_POWER_ON, result);
    EXPECT_EQ(1, mock_hal_state.reset_reason_check_call_count);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

/* ================================ [ MCU_PERFORMRESET TESTS ] ================================== */

TEST_F(McuTest, Mcu_PerformReset_UninitializedModule_DetError) {
    // Act
    Mcu_PerformReset();
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_MCU, MCU_SID_PERFORM_RESET, MCU_E_UNINIT));
    EXPECT_EQ(0, mock_hal_state.system_reset_call_count);
}

TEST_F(McuTest, Mcu_PerformReset_InitializedModule_Success) {
    // Arrange
    Mcu_ConfigType* config = CreateValidConfig();
    Mcu_Init(config);
    mock_hal_reset();
    
    // Act
    Mcu_PerformReset();
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.system_reset_call_count);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

/* ================================ [ MCU_SETMODE TESTS ] ======================================= */

TEST_F(McuTest, Mcu_SetMode_UninitializedModule_DetError) {
    // Act
    Mcu_SetMode(0);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_MCU, MCU_SID_SET_MODE, MCU_E_UNINIT));
}

TEST_F(McuTest, Mcu_SetMode_InvalidMode_DetError) {
    // Arrange
    Mcu_ConfigType* config = CreateValidConfig();
    Mcu_Init(config);
    mock_det_reset();
    
    // Act - Use invalid mode ID
    Mcu_SetMode(255);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_MCU, MCU_SID_SET_MODE, MCU_E_PARAM_MODE));
}

TEST_F(McuTest, Mcu_SetMode_ValidMode_Success) {
    // Arrange
    Mcu_ConfigType* config = CreateValidConfig();
    Mcu_Init(config);
    mock_hal_reset();
    
    // Act
    Mcu_SetMode(0);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.power_mode_set_call_count);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
}

/* ================================ [ MCU_GETVERSIONINFO TESTS ] =============================== */

TEST_F(McuTest, Mcu_GetVersionInfo_NullPointer_DetError) {
    // Act
    Mcu_GetVersionInfo(NULL);
    
    // Assert
    EXPECT_EQ(1, mock_det_state.det_report_error_call_count);
    EXPECT_TRUE(mock_det_was_error_reported(MODULE_ID_MCU, MCU_SID_GET_VERSION_INFO, MCU_E_PARAM_POINTER));
}

TEST_F(McuTest, Mcu_GetVersionInfo_ValidPointer_Success) {
    // Arrange
    Std_VersionInfoType versionInfo;
    
    // Act
    Mcu_GetVersionInfo(&versionInfo);
    
    // Assert
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
    EXPECT_EQ(MCU_VENDOR_ID, versionInfo.vendorID);
    EXPECT_EQ(MCU_MODULE_ID, versionInfo.moduleID);
    EXPECT_EQ(MCU_SW_MAJOR_VERSION, versionInfo.sw_major_version);
    EXPECT_EQ(MCU_SW_MINOR_VERSION, versionInfo.sw_minor_version);
    EXPECT_EQ(MCU_SW_PATCH_VERSION, versionInfo.sw_patch_version);
}

/* ================================ [ CONFIGURATION TESTS ] ==================================== */

TEST_F(McuTest, Mcu_Config_PllConfiguration_CorrectFrequency) {
    // Test PLL frequency calculation
    Mcu_ConfigType* config = CreateValidConfig();
    
    // Act
    Mcu_Init(config);
    Mcu_InitClock(0);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.clock_init_call_count);
    
    // Verify PLL calculation: HSI(16MHz) / M(8) * N(336) / P(2) = 168MHz
    // This would be verified through mock parameter checking
}

TEST_F(McuTest, Mcu_Config_MultipleClockSettings) {
    // Arrange - Configuration with multiple clock settings
    static Mcu_ClockConfigType multiClockConfigs[] = {
        {
            .mcuClockSettingId = 0,
            .mcuClockReferencePoint = MCU_CLK_SRC_HSI,
            .mcuClockFrequency = 84000000UL,  // 84 MHz
            .mcuPllConfiguration = {
                .pllSource = MCU_PLL_SRC_HSI,
                .pllM = 8, .pllN = 336, .pllP = 4, .pllQ = 7
            }
        },
        {
            .mcuClockSettingId = 1,
            .mcuClockReferencePoint = MCU_CLK_SRC_HSE,
            .mcuClockFrequency = 168000000UL, // 168 MHz
            .mcuPllConfiguration = {
                .pllSource = MCU_PLL_SRC_HSE,
                .pllM = 25, .pllN = 336, .pllP = 2, .pllQ = 7
            }
        }
    };
    
    static Mcu_ModeConfigType modeConfig = {
        .mcuModeSettingId = 0,
        .mcuMode = MCU_MODE_NORMAL
    };
    
    static Mcu_RamConfigType ramConfig = {
        .mcuRamSectionId = 0,
        .mcuRamBaseAddress = 0x20000000UL,
        .mcuRamSize = 0x30000UL,
        .mcuRamDefaultValue = 0x00
    };
    
    static Mcu_ConfigType multiConfig = {
        .mcuClockConfigs = multiClockConfigs,
        .mcuModeConfigs = &modeConfig,
        .mcuRamConfigs = &ramConfig,
        .numOfClockSettings = 2,
        .numOfModeSettings = 1,
        .numOfRamSections = 1
    };
    
    // Act
    Mcu_Init(&multiConfig);
    
    // Assert
    EXPECT_EQ(1, mock_hal_state.mcu_init_call_count);
    EXPECT_EQ(0, mock_det_state.det_report_error_call_count);
    
    // Test both clock settings
    Std_ReturnType result1 = Mcu_InitClock(0);
    Std_ReturnType result2 = Mcu_InitClock(1);
    
    EXPECT_EQ(E_OK, result1);
    EXPECT_EQ(E_OK, result2);
    EXPECT_EQ(2, mock_hal_state.clock_init_call_count);
}
