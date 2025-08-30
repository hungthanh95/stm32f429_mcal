/**
 * STM32F4 AUTOSAR MCAL - UART Implementation for printf
 * Copyright (C) 2025 STM32F4 Implementation
 * 
 * Simple UART implementation to support printf output
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include "uart_printf.h"
#include "../../../include/stm32f4_hal.h"
#include <stdio.h>
#include <errno.h>
#include <stdbool.h>

/* ================================ [ MACROS    ] ============================================== */
#define UART_TIMEOUT_MS     1000

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */
static void UART_Init(void);
static void UART_Transmit(uint8_t data);

/* ================================ [ DATAS     ] ============================================== */
static volatile bool uart_initialized = false;

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Initialize UART1 for printf output
 */
static void UART_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    if (uart_initialized) {
        return;
    }
    
    /* Enable UART1 and GPIOA clocks */
    __HAL_RCC_USART1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    /* Configure UART1 pins */
    /* PA9 - UART1_TX */
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    /* PA10 - UART1_RX */
    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    /* Configure UART1 */
    /* Disable UART1 first */
    CLEAR_BIT(USART1->CR1, USART_CR1_UE);
    
    /* Configure baud rate for 115200 bps */
    /* Assuming SystemCoreClock = 16MHz (HSI) */
    /* BRR = SystemCoreClock / baudrate = 16000000 / 115200 = 138.89 ≈ 139 */
    USART1->BRR = 139;
    
    /* Configure word length (8 bits), parity (none), stop bits (1) */
    CLEAR_BIT(USART1->CR1, USART_CR1_M);    /* 8 data bits */
    CLEAR_BIT(USART1->CR1, USART_CR1_PCE);  /* No parity */
    CLEAR_BIT(USART1->CR2, USART_CR2_STOP); /* 1 stop bit */
    
    /* Enable transmitter and receiver */
    SET_BIT(USART1->CR1, USART_CR1_TE | USART_CR1_RE);
    
    /* Enable UART1 */
    SET_BIT(USART1->CR1, USART_CR1_UE);
    
    uart_initialized = true;
}

/**
 * @brief Transmit one byte via UART1
 */
static void UART_Transmit(uint8_t data)
{
    uint32_t timeout = UART_TIMEOUT_MS * (SystemCoreClock / 1000000); /* Rough timeout */
    
    if (!uart_initialized) {
        UART_Init();
    }
    
    /* Wait for transmit data register to be empty */
    while (!(USART1->SR & USART_SR_TXE) && timeout--) {
        /* Wait or timeout */
    }
    
    if (timeout > 0) {
        /* Send data */
        USART1->DR = data;
        
        /* Wait for transmission to complete */
        timeout = UART_TIMEOUT_MS * (SystemCoreClock / 1000000);
        while (!(USART1->SR & USART_SR_TC) && timeout--) {
            /* Wait or timeout */
        }
    }
}

/**
 * @brief Redirect printf to UART
 * This function is called by printf to output characters
 */
int _write(int file, char *ptr, int len)
{
    int i;
    
    /* Only handle stdout and stderr */
    if (file != 1 && file != 2) {
        errno = EBADF;
        return -1;
    }
    
    /* Initialize UART if not done yet */
    if (!uart_initialized) {
        UART_Init();
    }
    
    /* Transmit each character */
    for (i = 0; i < len; i++) {
        /* Convert LF to CRLF */
        if (ptr[i] == '\n') {
            UART_Transmit('\r');
        }
        UART_Transmit(ptr[i]);
    }
    
    return len;
}

/**
 * @brief Initialize UART for printf (public function)
 */
void UART_Printf_Init(void)
{
    UART_Init();
}

/**
 * @brief Test UART functionality
 */
void UART_Test(void)
{
    UART_Init();
    
    /* Send test message */
    const char* test_msg = "UART Test: Hello World!\r\n";
    int len = 0;
    
    /* Calculate length */
    while (test_msg[len]) len++;
    
    /* Send via _write function */
    _write(1, (char*)test_msg, len);
}
