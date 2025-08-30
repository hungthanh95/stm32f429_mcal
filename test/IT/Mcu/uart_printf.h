/**
 * STM32F4 AUTOSAR MCAL - UART Printf Header
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Header file for UART printf functionality
 */

#ifndef UART_PRINTF_H
#define UART_PRINTF_H

/* ================================ [ INCLUDES  ] ============================================== */

/* ================================ [ MACROS    ] ============================================== */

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

/* ================================ [ DATAS     ] ============================================== */

/* ================================ [ FUNCTIONS ] ============================================== */

#endif /* UART_PRINTF_H */
