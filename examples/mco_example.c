/**
 * STM32F4 AUTOSAR MCAL - MCO (Main Clock Output) Example
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Example demonstrating how to use MCO pins to output clock signals for measurement
 * This example configures MCO1 (PA8) and MCO2 (PC9) to output different clock sources
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include "Mcu.h"
#include "stm32f4_hal.h"
#include "uart_printf.h"
#include <stdio.h>

/* ================================ [ MACROS    ] ============================================== */

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Main function demonstrating MCO usage
 */
int main(void)
{
    /* Initialize HAL */
    HAL_Init();

    /* Initialize UART for printf output */
    UART_Printf_Init();

    printf("\n=== STM32F4 MCO (Main Clock Output) Example ===\n");
    printf("This example demonstrates clock output on MCO pins\n\n");

    /* Initialize MCU driver */
    Mcu_Init(&Mcu_Config);

    /* Initialize clock system */
    if (Mcu_InitClock(0) != E_OK) {
        printf("ERROR: Failed to initialize clock!\n");
        Error_Handler();
    }

    printf("Clock system initialized successfully\n");
    SystemCoreClockUpdate();
    printf("System Clock: %lu Hz\n\n", SystemCoreClock);

    /* Example 1: Configure MCO1 (PA8) to output HSI clock (16MHz) */
    printf("Example 1: MCO1 (PA8) outputting HSI clock (16MHz)\n");
    printf("Connect oscilloscope to PA8 to measure 16MHz signal\n");

    if (Mcu_ConfigMco(MCU_MCO1, MCU_MCO_SRC_HSI, MCU_MCO_PRESCALER_1) == E_OK) {
        printf("MCO1 configured successfully\n");
    } else {
        printf("ERROR: Failed to configure MCO1\n");
    }

    /* Wait 2 seconds */
    HAL_Delay(2000);

    /* Example 2: Configure MCO1 to output PLL clock divided by 4 */
    printf("\nExample 2: MCO1 (PA8) outputting PLL clock / 4\n");
    printf("Expected frequency: %lu Hz\n", SystemCoreClock / 4);
    printf("Connect oscilloscope to PA8 to measure divided PLL signal\n");

    if (Mcu_ConfigMco(MCU_MCO1, MCU_MCO_SRC_PLL, MCU_MCO_PRESCALER_4) == E_OK) {
        printf("MCO1 reconfigured successfully\n");
    } else {
        printf("ERROR: Failed to reconfigure MCO1\n");
    }

    /* Wait 2 seconds */
    HAL_Delay(2000);

    /* Example 3: Configure MCO2 (PC9) to output HSE clock divided by 2 */
    printf("\nExample 3: MCO2 (PC9) outputting HSE clock / 2 (4MHz)\n");
    printf("Connect oscilloscope to PC9 to measure 4MHz signal\n");

    if (Mcu_ConfigMco(MCU_MCO2, MCU_MCO_SRC_HSE, MCU_MCO_PRESCALER_2) == E_OK) {
        printf("MCO2 configured successfully\n");
    } else {
        printf("ERROR: Failed to configure MCO2\n");
    }

    /* Wait 2 seconds */
    HAL_Delay(2000);

    /* Example 4: Disable MCO outputs */
    printf("\nExample 4: Disabling MCO outputs\n");

    Mcu_DisableMco(MCU_MCO1);
    Mcu_DisableMco(MCU_MCO2);
    printf("MCO outputs disabled\n");

    printf("\n=== MCO Example Complete ===\n");
    printf("Use oscilloscope to measure clock signals on:\n");
    printf("- PA8 (MCO1): Various clock sources\n");
    printf("- PC9 (MCO2): HSE divided by 2\n");
    printf("\nExpected frequencies:\n");
    printf("- HSI: 16MHz\n");
    printf("- PLL/4: %lu Hz\n", SystemCoreClock / 4);
    printf("- HSE/2: 4MHz\n", SystemCoreClock / 4);

    /* Infinite loop - MCO outputs remain active */
    while (1) {
        /* Toggle LEDs to indicate program is running */
        HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_13);  /* Green LED */
        HAL_Delay(500);
    }
}

/**
 * @brief Error Handler
 */
void Error_Handler(void)
{
    /* Enable GPIOG clock for LED indication */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;

    /* Configure Red LED (PG14) as output */
    GPIOG->MODER |= (1U << (14 * 2));
    GPIOG->MODER &= ~(2U << (14 * 2));

    /* Blink Red LED to indicate error */
    while (1) {
        GPIOG->ODR |= (1U << 14);   /* Red LED on */
        HAL_Delay(200);
        GPIOG->ODR &= ~(1U << 14);  /* Red LED off */
        HAL_Delay(200);
    }
}
