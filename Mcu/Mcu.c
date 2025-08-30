/**
 * STM32F4 AUTOSAR MCAL - MCU Driver Implementation
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * STM32F429 Discovery Board MCU Driver based on AUTOSAR principles
 * Reference: AUTOSAR SWS MCU Driver R22-11
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include "Mcu.h"
#include "stm32f4_hal.h"
#include "Std_Types.h"
#if (MCU_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

/* ================================ [ MACROS    ] ============================================== */
#define MCU_CLOCK_CONFIG_DEFAULT    0U
#define MCU_CLOCK_CONFIG_HSE_PLL    1U
#define MCU_CLOCK_CONFIG_HSI        2U

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */
static void Mcu_SystemClock_Config_Default(void);
static void Mcu_SystemClock_Config_HSE_PLL(void);
static void Mcu_SystemClock_Config_HSI(void);

/* ================================ [ DATAS     ] ============================================== */
static Mcu_StatusType mcuStatus = MCU_UNINIT;
static uint8_t currentClockConfig = MCU_CLOCK_CONFIG_DEFAULT;
static boolean mcuClockInitialized = FALSE; // SWS_Mcu_00013: track clock init status

/* Default Clock Configuration for STM32F429 Discovery
 * Using HSE 8MHz -> PLL -> 100MHz System Clock */
static const Mcu_ClockConfigType clockConfigs[] = {
    /* Config 0: Default HSE PLL configuration (100MHz) */
    {
        .cpuFreq = 100000000UL,        /* 100 MHz */
        .ahbFreq = 100000000UL,        /* 100 MHz */
        .apb1Freq = 25000000UL,        /* 25 MHz (max 42MHz) */
        .apb2Freq = 50000000UL,        /* 50 MHz (max 84MHz) */
        .clockSource = MCU_CLK_SRC_PLL,
        .pllSource = RCC_PLLSOURCE_HSE,
        .pllM = 4,                     /* HSE/4 = 8MHz/4 = 2MHz */
        .pllN = 100,                   /* 2MHz * 100 = 200MHz */
        .pllP = 2,                     /* 200MHz/2 = 100MHz */
        .pllQ = 4,                     /* For USB etc */
        .ahbPrescaler = 1,             /* No division */
        .apb1Prescaler = 4,            /* /4 = 25MHz */
        .apb2Prescaler = 2             /* /2 = 50MHz */
    },
    /* Config 1: HSE PLL High Performance (168MHz) */
    {
        .cpuFreq = 168000000UL,        /* 168 MHz */
        .ahbFreq = 168000000UL,        /* 168 MHz */
        .apb1Freq = 42000000UL,        /* 42 MHz */
        .apb2Freq = 84000000UL,        /* 84 MHz */
        .clockSource = MCU_CLK_SRC_PLL,
        .pllSource = RCC_PLLSOURCE_HSE,
        .pllM = 4,                     /* HSE/4 = 2MHz */
        .pllN = 168,                   /* 2MHz * 168 = 336MHz */
        .pllP = 2,                     /* 336MHz/2 = 168MHz */
        .pllQ = 7,                     /* For USB etc */
        .ahbPrescaler = 1,             /* No division */
        .apb1Prescaler = 4,            /* /4 = 42MHz */
        .apb2Prescaler = 2             /* /2 = 84MHz */
    },
    /* Config 2: HSI Low Power (16MHz) */
    {
        .cpuFreq = 16000000UL,         /* 16 MHz */
        .ahbFreq = 16000000UL,         /* 16 MHz */
        .apb1Freq = 16000000UL,        /* 16 MHz */
        .apb2Freq = 16000000UL,        /* 16 MHz */
        .clockSource = MCU_CLK_SRC_HSI,
        .pllSource = 0,                /* Not used */
        .pllM = 0,                     /* Not used */
        .pllN = 0,                     /* Not used */
        .pllP = 0,                     /* Not used */
        .pllQ = 0,                     /* Not used */
        .ahbPrescaler = 1,             /* No division */
        .apb1Prescaler = 1,            /* No division */
        .apb2Prescaler = 1             /* No division */
    }
};

const Mcu_ConfigType Mcu_Config = {
    .clockConfigs = clockConfigs,
    .numOfClockConfigs = sizeof(clockConfigs) / sizeof(clockConfigs[0])
};

/* ================================ [ LOCALS    ] ============================================== */

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Initialize MCU driver
 * @param ConfigPtr Pointer to MCU configuration
 */
/**
 * @brief Initialize MCU driver
 * @param ConfigPtr Pointer to MCU configuration
 * @requirement SWS_Mcu_00005 - Mcu_Init shall initialize the MCU module
 * @requirement SWS_Mcu_00006 - If development error detection is enabled, Mcu_Init shall check ConfigPtr for NULL
 */
void Mcu_Init(const Mcu_ConfigType *ConfigPtr)
{
#if (MCU_DEV_ERROR_DETECT == STD_ON)
    if (ConfigPtr == NULL) {
        Det_ReportError(MODULE_ID_MCU, 0, 0x00, MCU_E_PARAM_POINTER); // SID 0x00: Init
        return;
    }
#endif
    /* Initialize HAL Library */
    if (HAL_Init() != HAL_OK) {
        // Optionally report error
        return;
    }
    /* Enable Power Control Clock */
    __HAL_RCC_PWR_CLK_ENABLE();
    /* Configure Voltage Scaling */
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
    mcuStatus = MCU_INIT;
}

/**
 * @brief Initialize MCU clock
 * @param ClockSetting Clock configuration ID
 * @return E_OK: success, E_NOT_OK: failure
 */
/**
 * @brief Initialize MCU clock
 * @param ClockSetting Clock configuration ID
 * @return E_OK: success, E_NOT_OK: failure
 * @requirement SWS_Mcu_00013 - Mcu_InitClock shall initialize the MCU clock
 * @requirement SWS_Mcu_00014 - If development error detection is enabled, Mcu_InitClock shall check for uninit
 */
Std_ReturnType Mcu_InitClock(Mcu_ClockType ClockSetting)
{
#if (MCU_DEV_ERROR_DETECT == STD_ON)
    if (mcuStatus != MCU_INIT) {
        Det_ReportError(MODULE_ID_MCU, 0, 0x01, MCU_E_UNINIT); // SID 0x01: InitClock
        return E_NOT_OK;
    }
    if (mcuClockInitialized) {
        // SWS_Mcu_00013: Only allow one-time clock init
        Det_ReportError(MODULE_ID_MCU, 0, 0x01, MCU_E_INIT_FAILED);
        return E_NOT_OK;
    }
    if (ClockSetting >= Mcu_Config.numOfClockConfigs) {
        Det_ReportError(MODULE_ID_MCU, 0, 0x01, MCU_E_PARAM_CLOCK);
        return E_NOT_OK;
    }
#endif
    // Optionally: kiểm tra chi tiết config (PLL lock, tần số, ...)
    // (Chưa thực hiện kiểm tra sâu, có thể bổ sung nếu cần)
    switch (ClockSetting) {
        case MCU_CLK_SRC_HSI:
            Mcu_SystemClock_Config_HSI();
            break;
        case MCU_CLK_SRC_HSE:
        case MCU_CLK_SRC_PLL:
            Mcu_SystemClock_Config_HSE_PLL();
            break;
        default:
#if (MCU_DEV_ERROR_DETECT == STD_ON)
            Det_ReportError(MODULE_ID_MCU, 0, 0x01, MCU_E_PARAM_CLOCK);
#endif
            return E_NOT_OK;
    }
    SystemCoreClockUpdate();
    if (SysTick_Config(SystemCoreClock / 1000UL) != 0) {
#if (MCU_DEV_ERROR_DETECT == STD_ON)
        Det_ReportError(MODULE_ID_MCU, 0, 0x01, MCU_E_INIT_FAILED);
#endif
        return E_NOT_OK;
    }
    currentClockConfig = ClockSetting;
    mcuClockInitialized = TRUE;
    return E_OK;
}
/**
 * @brief Distribute PLL clock (not required for STM32F4, stub for SWS_Mcu_00022)
 * @requirement SWS_Mcu_00022 - Mcu_DistributePllClock shall distribute PLL clock if needed
 */
void Mcu_DistributePllClock(void)
{
    // Not required for STM32F4, stub only
}

/**
 * @brief Get RAM section state (not implemented, stub for SWS_Mcu_00023)
 * @requirement SWS_Mcu_00023 - Mcu_GetRamState shall return RAM section state
 */
Std_ReturnType Mcu_GetRamState(uint8_t RamSection)
{
    // Not implemented for STM32F4, always return E_NOT_OK
    (void)RamSection;
    return E_NOT_OK;
}

/**
 * @brief Get reset reason
 * @return Reset reason
 * @requirement SWS_Mcu_00019 - Mcu_GetResetReason shall return the reset reason
 */
Mcu_ResetType Mcu_GetResetReason(void)
{
    uint32_t resetFlags = RCC->CSR;
    if (resetFlags & RCC_CSR_PORRSTF) {
        return MCU_RESET_POWER_ON;
    } else if (resetFlags & RCC_CSR_WDGRSTF) {
        return MCU_RESET_WATCHDOG;
    } else if (resetFlags & RCC_CSR_SFTRSTF) {
        return MCU_RESET_SOFTWARE;
    } else if (resetFlags & RCC_CSR_PINRSTF) {
        return MCU_RESET_EXTERNAL;
    }
    return MCU_RESET_UNDEFINED;
}

/**
 * @brief Clear reset reason flags
 * @requirement SWS_Mcu_00020 - Mcu_ClearResetFlags shall clear the reset reason flags
 */
void Mcu_ClearResetFlags(void)
{
    RCC->CSR |= RCC_CSR_RMVF;
}

/**
 * @brief Perform microcontroller reset
 * @requirement SWS_Mcu_00021 - Mcu_PerformReset shall perform a microcontroller reset
 */
void Mcu_PerformReset(void)
{
    NVIC_SystemReset();
}

/**
 * @brief Initialize RAM section (not implemented, stub for SWS_Mcu_00016)
 * @requirement SWS_Mcu_00016 - Mcu_InitRamSection shall initialize RAM section
 */
Std_ReturnType Mcu_InitRamSection(uint8_t RamSection)
{
    // Not implemented for STM32F4, always return E_NOT_OK
    (void)RamSection;
    return E_NOT_OK;
}

/**
 * @brief Get PLL status (not implemented, stub for SWS_Mcu_00018)
 * @requirement SWS_Mcu_00018 - Mcu_GetPllStatus shall return PLL lock status
 */
uint8_t Mcu_GetPllStatus(void)
{
    // Not implemented for STM32F4, always return 0 (unlocked)
    return 0;
}

/**
 * @brief Get raw reset value (SWS_Mcu_00025)
 * @requirement SWS_Mcu_00025 - Mcu_GetResetRawValue shall return the raw reset value
 */
uint32_t Mcu_GetResetRawValue(void)
{
    return RCC->CSR;
}

/**
 * @brief Set MCU mode (Sleep/Stop/Standby) for STM32F4
 * @requirement SWS_Mcu_00027 - Mcu_SetMode shall set MCU low power mode
 * @param McuMode: 0=Sleep, 1=Stop, 2=Standby
 * @return E_OK if success, E_NOT_OK if invalid mode or not allowed
 */
Std_ReturnType Mcu_SetMode(uint8_t McuMode)
{
#if (MCU_DEV_ERROR_DETECT == STD_ON)
    if (mcuStatus != MCU_INIT) {
        Det_ReportError(MODULE_ID_MCU, 0, 0x03, MCU_E_UNINIT); // SID 0x03: SetMode
        return E_NOT_OK;
    }
#endif
    switch (McuMode) {
        case 0: // Sleep mode
            /* Clear SLEEPDEEP bit to enter Sleep mode */
            SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk;
            __WFI();
            return E_OK;
        case 1: // Stop mode
            /* Set SLEEPDEEP bit */
            SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
            /* Clear PDDS bit, set LPDS if needed */
            PWR->CR &= ~PWR_CR_PDDS;
            // Optionally: PWR->CR |= PWR_CR_LPDS; // Low-power regulator
            __WFI();
            return E_OK;
        case 2: // Standby mode
            /* Set SLEEPDEEP bit */
            SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
            /* Set PDDS bit */
            PWR->CR |= PWR_CR_PDDS;
            /* Clear Wakeup flag */
            PWR->CR |= PWR_CR_CWUF;
            __WFI();
            return E_OK;
        default:
#if (MCU_DEV_ERROR_DETECT == STD_ON)
            Det_ReportError(MODULE_ID_MCU, 0, 0x03, MCU_E_PARAM_MODE);
#endif
            return E_NOT_OK;
    }
}

/**
 * @brief Get version information
 * @param versioninfo Pointer to version info struct
 * @requirement SWS_Mcu_00124 - The function Mcu_GetVersionInfo shall return the version information of this module
 */
#if (MCU_VERSION_INFO_API == STD_ON)
void Mcu_GetVersionInfo(Std_VersionInfoType *versioninfo)
{
#if (MCU_DEV_ERROR_DETECT == STD_ON)
    if (versioninfo == NULL) {
        Det_ReportError(MODULE_ID_MCU, 0, 0x02, MCU_E_PARAM_POINTER); // SID 0x02: GetVersionInfo
        return;
    }
#endif
    versioninfo->vendorID = 0xFFFF; // Set your vendor ID
    versioninfo->moduleID = MODULE_ID_MCU;
    versioninfo->sw_major_version = 1;
    versioninfo->sw_minor_version = 0;
    versioninfo->sw_patch_version = 0;
}
#endif

/* ================================ [ LOCALS    ] ============================================== */

/**
 * @brief Configure system clock to default 100MHz using HSE and PLL
 */
static void Mcu_SystemClock_Config_Default(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    
    /* Configure the main internal regulator output voltage */
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
    
    /* Initializes the RCC Oscillators */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 4;
    RCC_OscInitStruct.PLL.PLLN = 100;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = 4;
    
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
        Error_Handler();
    }
    
    /* Initializes the CPU, AHB and APB buses clocks */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;
    
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK) {
        Error_Handler();
    }
}

/**
 * @brief Configure system clock to high performance 168MHz using HSE and PLL
 */
static void Mcu_SystemClock_Config_HSE_PLL(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    
    /* Configure the main internal regulator output voltage */
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
    
    /* Initializes the RCC Oscillators */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 4;
    RCC_OscInitStruct.PLL.PLLN = 168;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = 7;
    
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
        Error_Handler();
    }
    
    /* Initializes the CPU, AHB and APB buses clocks */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;
    
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK) {
        Error_Handler();
    }
}

/**
 * @brief Configure system clock to low power 16MHz using HSI
 */
static void Mcu_SystemClock_Config_HSI(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    
    /* Configure the main internal regulator output voltage */
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);
    
    /* Initializes the RCC Oscillators */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
    
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
        Error_Handler();
    }
    
    /* Initializes the CPU, AHB and APB buses clocks */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK) {
        Error_Handler();
    }
}

/**
 * @brief Configure MCO (Main Clock Output) pin
 * @param McoId MCO identifier (MCU_MCO1 or MCU_MCO2)
 * @param ClockSource Clock source for MCO output
 * @param Prescaler Prescaler value for MCO output
 * @return E_OK: success, E_NOT_OK: failure
 */
Std_ReturnType Mcu_ConfigMco(uint8_t McoId, uint8_t ClockSource, uint8_t Prescaler)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

#if (MCU_DEV_ERROR_DETECT == STD_ON)
    if (mcuStatus != MCU_INIT) {
        Det_ReportError(MODULE_ID_MCU, 0, 0, MCU_E_UNINIT);
        return E_NOT_OK;
    }
#endif

    if (McoId == MCU_MCO1) {
        /* Configure PA8 for MCO1 */
        __HAL_RCC_GPIOA_CLK_ENABLE();

        GPIO_InitStruct.Pin = GPIO_PIN_8;
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
        GPIO_InitStruct.Alternate = GPIO_AF0_MCO;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

        /* Configure MCO1 source and prescaler */
        RCC->CFGR &= ~(RCC_CFGR_MCO1 | RCC_CFGR_MCO1PRE);
        RCC->CFGR |= (ClockSource << RCC_CFGR_MCO1_Pos) | (Prescaler << RCC_CFGR_MCO1PRE_Pos);

    } else if (McoId == MCU_MCO2) {
        /* Configure PC9 for MCO2 */
        __HAL_RCC_GPIOC_CLK_ENABLE();

        GPIO_InitStruct.Pin = GPIO_PIN_9;
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
        GPIO_InitStruct.Alternate = GPIO_AF0_MCO;
        HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

        /* Configure MCO2 source and prescaler - STM32F4 specific bit positions */
        /* MCO2PRE[2:0] = bits 27-29, MCO2[1:0] = bits 30-31 */
        RCC->CFGR &= ~(0x07 << 27);  /* Clear MCO2 and MCO2PRE bits */
        RCC->CFGR |= ((Prescaler & 0x07) << 27) | ((ClockSource & 0x03) << 30);

    } else {
#if (MCU_DEV_ERROR_DETECT == STD_ON)
        Det_ReportError(MODULE_ID_MCU, 0, 0, MCU_E_PARAM_CONFIG);
#endif
        return E_NOT_OK;
    }

    return E_OK;
}

/**
 * @brief Enable MCO output
 * @param McoId MCO identifier (MCU_MCO1 or MCU_MCO2)
 * @return E_OK: success, E_NOT_OK: failure
 */
Std_ReturnType Mcu_EnableMco(uint8_t McoId)
{
#if (MCU_DEV_ERROR_DETECT == STD_ON)
    if (mcuStatus != MCU_INIT) {
        Det_ReportError(MODULE_ID_MCU, 0, 0, MCU_E_UNINIT);
        return E_NOT_OK;
    }
#endif

    if (McoId == MCU_MCO1) {
        /* MCO1 is enabled by configuring the source (already done in Mcu_ConfigMco) */
        /* The output is active as long as the GPIO is configured */
        return E_OK;
    } else if (McoId == MCU_MCO2) {
        /* MCO2 is enabled by configuring the source (already done in Mcu_ConfigMco) */
        /* The output is active as long as the GPIO is configured */
        return E_OK;
    } else {
#if (MCU_DEV_ERROR_DETECT == STD_ON)
        Det_ReportError(MODULE_ID_MCU, 0, 0, MCU_E_PARAM_CONFIG);
#endif
        return E_NOT_OK;
    }
}

/**
 * @brief Disable MCO output
 * @param McoId MCO identifier (MCU_MCO1 or MCU_MCO2)
 * @return E_OK: success, E_NOT_OK: failure
 */
Std_ReturnType Mcu_DisableMco(uint8_t McoId)
{
#if (MCU_DEV_ERROR_DETECT == STD_ON)
    if (mcuStatus != MCU_INIT) {
        Det_ReportError(MODULE_ID_MCU, 0, 0, MCU_E_UNINIT);
        return E_NOT_OK;
    }
#endif

    if (McoId == MCU_MCO1) {
        /* Disable MCO1 by clearing the source */
        RCC->CFGR &= ~RCC_CFGR_MCO1;
        /* Configure PA8 as input to disable output */
        GPIO_InitTypeDef GPIO_InitStruct = {0};
        GPIO_InitStruct.Pin = GPIO_PIN_8;
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        return E_OK;
    } else if (McoId == MCU_MCO2) {
        /* Disable MCO2 by clearing the source */
        RCC->CFGR &= ~RCC_CFGR_MCO2;
        /* Configure PC9 as input to disable output */
        GPIO_InitTypeDef GPIO_InitStruct = {0};
        GPIO_InitStruct.Pin = GPIO_PIN_9;
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
        return E_OK;
    } else {
#if (MCU_DEV_ERROR_DETECT == STD_ON)
        Det_ReportError(MODULE_ID_MCU, 0, 0, MCU_E_PARAM_CONFIG);
#endif
        return E_NOT_OK;
    }
}

/**
 * @brief Error Handler
 */
void Error_Handler(void)
{
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    
    /* Enable GPIOG clock for LED indication */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;
    
    /* Configure Red LED (PG14) as output */
    GPIOG->MODER |= (1U << (14 * 2));
    GPIOG->MODER &= ~(2U << (14 * 2));
    
    /* Blink Red LED rapidly to indicate error */
    while (1)
    {
        GPIOG->ODR |= (1U << 14);   // Red LED on
        for(volatile int i = 0; i < 100000; i++);  // Short delay
        GPIOG->ODR &= ~(1U << 14);  // Red LED off  
        for(volatile int i = 0; i < 100000; i++);  // Short delay
    }
}
