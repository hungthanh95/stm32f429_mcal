/**
 * Mock header for STM32F4 HAL - Unit Test Support
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Mock implementation for STM32F4 HAL functions used in Port module testing
 */
#ifndef MOCK_STM32F4_HAL_H
#define MOCK_STM32F4_HAL_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ================================ [ MOCK TYPES ] ============================================== */
typedef struct {
    uint32_t Pin;
    uint32_t Mode;
    uint32_t Pull;
    uint32_t Speed;
    uint32_t Alternate;
} GPIO_InitTypeDef;

typedef struct {
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFR[2];
} GPIO_TypeDef;

typedef enum {
    GPIO_PIN_RESET = 0,
    GPIO_PIN_SET
} GPIO_PinState;

/* ================================ [ MOCK DEFINES ] ============================================ */
/* GPIO Modes */
#define GPIO_MODE_INPUT                     0x00000000U
#define GPIO_MODE_OUTPUT_PP                 0x00000001U
#define GPIO_MODE_AF_PP                     0x00000002U
#define GPIO_MODE_ANALOG                    0x00000003U

/* GPIO Pull */
#define GPIO_NOPULL                         0x00000000U
#define GPIO_PULLUP                         0x00000001U
#define GPIO_PULLDOWN                       0x00000002U

/* GPIO Speed */
#define GPIO_SPEED_FREQ_LOW                 0x00000000U
#define GPIO_SPEED_FREQ_MEDIUM              0x00000001U
#define GPIO_SPEED_FREQ_HIGH                0x00000002U
#define GPIO_SPEED_FREQ_VERY_HIGH           0x00000003U

/* GPIO Alternate Functions */
#define GPIO_AF7_USART1                     0x07U
#define GPIO_AF9_CAN1                       0x09U

/* GPIO Ports Mock Addresses */
extern GPIO_TypeDef* GPIOA;
extern GPIO_TypeDef* GPIOB;
extern GPIO_TypeDef* GPIOC;
extern GPIO_TypeDef* GPIOD;
extern GPIO_TypeDef* GPIOE;
extern GPIO_TypeDef* GPIOF;
extern GPIO_TypeDef* GPIOG;
extern GPIO_TypeDef* GPIOH;
extern GPIO_TypeDef* GPIOI;

/* ================================ [ MOCK FUNCTIONS ] ========================================== */
/* Mock function call tracking */
typedef struct {
    int hal_gpio_init_call_count;
    int hal_gpio_write_pin_call_count;
    int hal_gpio_read_pin_call_count;
    int hal_gpio_toggle_pin_call_count;
    int rcc_clock_enable_call_count;
    GPIO_InitTypeDef last_gpio_init_struct;
    GPIO_TypeDef* last_gpio_port;
    uint32_t last_gpio_pin;
    GPIO_PinState last_gpio_state;
} MockHalState;

extern MockHalState mock_hal_state;

/* Reset mock state */
void mock_hal_reset(void);

/* HAL Functions */
void HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef *GPIO_Init);
void HAL_GPIO_WritePin(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin, GPIO_PinState PinState);
GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin);
void HAL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin);

/* RCC Clock Enable Macros */
#define __HAL_RCC_GPIOA_CLK_ENABLE()    do { mock_hal_state.rcc_clock_enable_call_count++; } while(0)
#define __HAL_RCC_GPIOB_CLK_ENABLE()    do { mock_hal_state.rcc_clock_enable_call_count++; } while(0)
#define __HAL_RCC_GPIOC_CLK_ENABLE()    do { mock_hal_state.rcc_clock_enable_call_count++; } while(0)
#define __HAL_RCC_GPIOD_CLK_ENABLE()    do { mock_hal_state.rcc_clock_enable_call_count++; } while(0)
#define __HAL_RCC_GPIOE_CLK_ENABLE()    do { mock_hal_state.rcc_clock_enable_call_count++; } while(0)
#define __HAL_RCC_GPIOF_CLK_ENABLE()    do { mock_hal_state.rcc_clock_enable_call_count++; } while(0)
#define __HAL_RCC_GPIOG_CLK_ENABLE()    do { mock_hal_state.rcc_clock_enable_call_count++; } while(0)
#define __HAL_RCC_GPIOH_CLK_ENABLE()    do { mock_hal_state.rcc_clock_enable_call_count++; } while(0)
#define __HAL_RCC_GPIOI_CLK_ENABLE()    do { mock_hal_state.rcc_clock_enable_call_count++; } while(0)

#ifdef __cplusplus
}
#endif

#endif /* MOCK_STM32F4_HAL_H */
