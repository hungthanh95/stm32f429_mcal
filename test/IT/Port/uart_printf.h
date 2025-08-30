/**
 * STM32F4 AUTOSAR MCAL - UART Printf Header
 * Copyright (C) 2025 STM32F4 Implementation
 * 
 * UART implementation header for printf support
 */

#ifndef UART_PRINTF_H
#define UART_PRINTF_H

/* ================================ [ INCLUDES  ] ============================================== */
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ================================ [ MACROS    ] ============================================== */

/* UART GPIO pin definitions */
#define UART_TX_PIN         GPIO_PIN_9      /* PA9 - UART1_TX */
#define UART_RX_PIN         GPIO_PIN_10     /* PA10 - UART1_RX */
#define UART_GPIO_PORT      GPIOA
#define UART_AF             GPIO_AF7_USART1

/* UART configuration */
#define UART_BAUDRATE       115200
#define UART_INSTANCE       USART1

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */

/**
 * @brief Initialize UART for printf output
 */
void UART_Printf_Init(void);

/**
 * @brief Test UART functionality
 */
void UART_Test(void);

/**
 * @brief Low-level write function for printf redirection
 * @param file File descriptor (1=stdout, 2=stderr)
 * @param ptr Pointer to data buffer
 * @param len Number of bytes to write
 * @return Number of bytes written, or -1 on error
 */
int _write(int file, char *ptr, int len);

#ifdef __cplusplus
}
#endif

#endif /* UART_PRINTF_H */
