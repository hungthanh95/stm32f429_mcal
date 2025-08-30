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
void Mcu_Init(const Mcu_ConfigType *ConfigPtr)
{
    /* Initialize HAL Library */
    if (HAL_Init() != HAL_OK) {
        /* Initialization Error */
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
Std_ReturnType Mcu_InitClock(Mcu_ClockType ClockSetting)
{
    if (mcuStatus != MCU_INIT) {
        return E_NOT_OK;
    }
    
    if (ClockSetting >= Mcu_Config.numOfClockConfigs) {
        return E_NOT_OK;
    }
    
    switch (ClockSetting) {
        case MCU_CLK_SRC_HSI:    // 0U - HSI
            Mcu_SystemClock_Config_HSI();
            break;
        case MCU_CLK_SRC_HSE:    // 1U - HSE
            Mcu_SystemClock_Config_HSE_PLL();
            break;
        case MCU_CLK_SRC_PLL:    // 2U - PLL
            Mcu_SystemClock_Config_HSE_PLL();
            break;
        default:
            return E_NOT_OK;
    }
    
    /* CRITICAL: Update SystemCoreClock variable after clock configuration */
    SystemCoreClockUpdate();
    
    /* IMPORTANT: Reconfigure SysTick for HAL_Delay() to work properly */
    if (SysTick_Config(SystemCoreClock / 1000UL) != 0) {
        /* SysTick configuration failed */
        return E_NOT_OK;
    }
    
    currentClockConfig = ClockSetting;
    return E_OK;
}

/**
 * @brief Get reset reason
 * @return Reset reason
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
 */
void Mcu_ClearResetFlags(void)
{
    /* Clear reset flags */
    RCC->CSR |= RCC_CSR_RMVF;
}

/**
 * @brief Perform microcontroller reset
 */
void Mcu_PerformReset(void)
{
    /* System Reset */
    NVIC_SystemReset();
}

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
