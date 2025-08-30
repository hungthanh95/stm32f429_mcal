/**
 * STM32F4 AUTOSAR MCAL - MCU Driver Header
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * STM32F429 Discovery Board MCU Driver Header based on AUTOSAR principles
 * Reference: AUTOSAR SWS MCU Driver R22-11
 */
#ifndef MCU_H
#define MCU_H

/* ================================ [ INCLUDES  ] ============================================== */
#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ================================ [ MACROS    ] ============================================== */
/* Module ID for MCU */
#define MODULE_ID_MCU                   101U

/* Development error detection */
#ifndef MCU_DEV_ERROR_DETECT
#define MCU_DEV_ERROR_DETECT            STD_ON  /* Enable/Disable development error detection */
#endif

/* Version info API */
#ifndef MCU_VERSION_INFO_API
#define MCU_VERSION_INFO_API            STD_ON  /* Enable/Disable version info API */
#endif
/**
 * @brief Get version information
 * @param versioninfo Pointer to version info struct
 * @requirement SWS_Mcu_00124 - The function Mcu_GetVersionInfo shall return the version information of this module
 */
#if (MCU_VERSION_INFO_API == STD_ON)
void Mcu_GetVersionInfo(Std_VersionInfoType *versioninfo);
#endif

/* MCU Error Codes */
#define MCU_E_PARAM_CONFIG              0x0AU
#define MCU_E_PARAM_CLOCK               0x0BU
#define MCU_E_PARAM_MODE                0x0CU
#define MCU_E_PARAM_RAMSECTION          0x0DU
#define MCU_E_PLL_NOT_LOCKED            0x0EU
#define MCU_E_UNINIT                    0x0FU
#define MCU_E_PARAM_POINTER             0x10U
#define MCU_E_INIT_FAILED               0x11U

/* Reset Reason Values */
#define MCU_RESET_UNDEFINED             0x00U
#define MCU_RESET_POWER_ON              0x01U  
#define MCU_RESET_WATCHDOG              0x02U
#define MCU_RESET_SOFTWARE              0x03U
#define MCU_RESET_EXTERNAL              0x04U

/* Clock Source Configuration */
#define MCU_CLK_SRC_HSI                 0U  /* High Speed Internal (16MHz) */
#define MCU_CLK_SRC_HSE                 1U  /* High Speed External */  
#define MCU_CLK_SRC_PLL                 2U  /* Phase Locked Loop */

/* MCO (Main Clock Output) Configuration */
#define MCU_MCO1                        0U  /* MCO1 output (PA8) */
#define MCU_MCO2                        1U  /* MCO2 output (PC9) */

/* MCO Clock Source Selection */
#define MCU_MCO_SRC_HSI                 0U  /* HSI clock selected */
#define MCU_MCO_SRC_LSE                 1U  /* LSE oscillator selected */
#define MCU_MCO_SRC_HSE                 2U  /* HSE oscillator selected */
#define MCU_MCO_SRC_PLL                 3U  /* PLL clock selected */

/* MCO Prescaler Values */
#define MCU_MCO_PRESCALER_1             0U  /* No division */
#define MCU_MCO_PRESCALER_2             4U  /* Division by 2 */
#define MCU_MCO_PRESCALER_3             5U  /* Division by 3 */
#define MCU_MCO_PRESCALER_4             6U  /* Division by 4 */
#define MCU_MCO_PRESCALER_5             7U  /* Division by 5 */

/* ================================ [ TYPES     ] ============================================== */
typedef enum {
    MCU_UNINIT = 0,
    MCU_INIT
} Mcu_StatusType;

typedef uint8_t Mcu_ResetType;
typedef uint8_t Mcu_ClockType;

typedef struct {
    uint32_t cpuFreq;         /* CPU frequency in Hz */
    uint32_t ahbFreq;         /* AHB frequency in Hz */
    uint32_t apb1Freq;        /* APB1 frequency in Hz */
    uint32_t apb2Freq;        /* APB2 frequency in Hz */
    uint8_t clockSource;      /* Clock source: HSI, HSE, or PLL */
    uint8_t pllSource;        /* PLL source: HSI or HSE */
    uint8_t pllM;             /* PLL M divider */
    uint16_t pllN;            /* PLL N multiplier */
    uint8_t pllP;             /* PLL P divider */
    uint8_t pllQ;             /* PLL Q divider */
    uint8_t ahbPrescaler;     /* AHB prescaler */
    uint8_t apb1Prescaler;    /* APB1 prescaler */
    uint8_t apb2Prescaler;    /* APB2 prescaler */
} Mcu_ClockConfigType;

typedef struct {
    const Mcu_ClockConfigType *clockConfigs;
    uint8_t numOfClockConfigs;
} Mcu_ConfigType;

/* ================================ [ DECLARES  ] ============================================== */
extern const Mcu_ConfigType Mcu_Config;

/* ================================ [ DATAS     ] ============================================== */

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Initialize MCU driver
 * @param ConfigPtr Pointer to MCU configuration
 */
void Mcu_Init(const Mcu_ConfigType *ConfigPtr);

/**
 * @brief Initialize MCU clock
 * @param ClockSetting Clock configuration ID
 * @return E_OK: success, E_NOT_OK: failure
 */
Std_ReturnType Mcu_InitClock(Mcu_ClockType ClockSetting);

/**
 * @brief Get reset reason
 * @return Reset reason
 */
Mcu_ResetType Mcu_GetResetReason(void);

/**
 * @brief Clear reset reason flags
 */
void Mcu_ClearResetFlags(void);

/**
 * @brief Perform microcontroller reset
 */
void Mcu_PerformReset(void);

/**
 * @brief Error Handler
 */
void Error_Handler(void);

/**
 * @brief Initialize RAM section (not implemented, stub for SWS_Mcu_00016)
 */
Std_ReturnType Mcu_InitRamSection(uint8_t RamSection);

/**
 * @brief Get PLL status (not implemented, stub for SWS_Mcu_00018)
 */
uint8_t Mcu_GetPllStatus(void);

/**
 * @brief Get raw reset value (SWS_Mcu_00025)
 */
uint32_t Mcu_GetResetRawValue(void);

/**
 * @brief Set MCU mode (not implemented, stub for SWS_Mcu_00027)
 */
Std_ReturnType Mcu_SetMode(uint8_t McuMode);

/**
 * @brief Distribute PLL clock (not required for STM32F4, stub for SWS_Mcu_00022)
 */
void Mcu_DistributePllClock(void);

/**
 * @brief Get RAM section state (not implemented, stub for SWS_Mcu_00023)
 */
Std_ReturnType Mcu_GetRamState(uint8_t RamSection);

/**
 * @brief Configure MCO (Main Clock Output) pin
 * @param McoId MCO identifier (MCU_MCO1 or MCU_MCO2)
 * @param ClockSource Clock source for MCO output
 * @param Prescaler Prescaler value for MCO output
 * @return E_OK: success, E_NOT_OK: failure
 */
Std_ReturnType Mcu_ConfigMco(uint8_t McoId, uint8_t ClockSource, uint8_t Prescaler);

/**
 * @brief Enable MCO output
 * @param McoId MCO identifier (MCU_MCO1 or MCU_MCO2)
 * @return E_OK: success, E_NOT_OK: failure
 */
Std_ReturnType Mcu_EnableMco(uint8_t McoId);

/**
 * @brief Disable MCO output
 * @param McoId MCO identifier (MCU_MCO1 or MCU_MCO2)
 * @return E_OK: success, E_NOT_OK: failure
 */
Std_ReturnType Mcu_DisableMco(uint8_t McoId);

#ifdef __cplusplus
}
#endif

#endif /* MCU_H */
