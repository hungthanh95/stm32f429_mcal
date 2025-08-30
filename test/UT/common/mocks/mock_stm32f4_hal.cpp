/**
 * Mock implementation for STM32F4 HAL - Unit Test Support
 * Copyright (C) 2025 STM32F4 Implementation
 */

#include "mock_stm32f4_hal.h"
#include <string.h>

/* ================================ [ MOCK DATA ] =============================================== */
/* Mock state tracking */
MockHalState mock_hal_state = {0};

/* Mock GPIO port instances */
static GPIO_TypeDef mock_gpioa;
static GPIO_TypeDef mock_gpiob;
static GPIO_TypeDef mock_gpioc;
static GPIO_TypeDef mock_gpiod;
static GPIO_TypeDef mock_gpioe;
static GPIO_TypeDef mock_gpiof;
static GPIO_TypeDef mock_gpiog;
static GPIO_TypeDef mock_gpioh;
static GPIO_TypeDef mock_gpioi;

/* GPIO port pointers */
GPIO_TypeDef* GPIOA = &mock_gpioa;
GPIO_TypeDef* GPIOB = &mock_gpiob;
GPIO_TypeDef* GPIOC = &mock_gpioc;
GPIO_TypeDef* GPIOD = &mock_gpiod;
GPIO_TypeDef* GPIOE = &mock_gpioe;
GPIO_TypeDef* GPIOF = &mock_gpiof;
GPIO_TypeDef* GPIOG = &mock_gpiog;
GPIO_TypeDef* GPIOH = &mock_gpioh;
GPIO_TypeDef* GPIOI = &mock_gpioi;

/* ================================ [ MOCK FUNCTIONS ] ========================================== */

/**
 * @brief Reset mock state
 */
void mock_hal_reset(void)
{
    memset(&mock_hal_state, 0, sizeof(MockHalState));
    
    /* Reset GPIO port registers */
    memset(&mock_gpioa, 0, sizeof(GPIO_TypeDef));
    memset(&mock_gpiob, 0, sizeof(GPIO_TypeDef));
    memset(&mock_gpioc, 0, sizeof(GPIO_TypeDef));
    memset(&mock_gpiod, 0, sizeof(GPIO_TypeDef));
    memset(&mock_gpioe, 0, sizeof(GPIO_TypeDef));
    memset(&mock_gpiof, 0, sizeof(GPIO_TypeDef));
    memset(&mock_gpiog, 0, sizeof(GPIO_TypeDef));
    memset(&mock_gpioh, 0, sizeof(GPIO_TypeDef));
    memset(&mock_gpioi, 0, sizeof(GPIO_TypeDef));
}

/**
 * @brief Mock HAL_GPIO_Init function
 */
void HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef *GPIO_Init)
{
    mock_hal_state.hal_gpio_init_call_count++;
    mock_hal_state.last_gpio_port = GPIOx;
    
    if (GPIO_Init != NULL) {
        mock_hal_state.last_gpio_init_struct = *GPIO_Init;
    }
    
    /* Simulate register updates */
    if (GPIOx != NULL && GPIO_Init != NULL) {
        /* Update MODER register */
        uint32_t pin_position = 0;
        uint32_t pin = GPIO_Init->Pin;
        
        while (pin > 1) {
            pin >>= 1;
            pin_position++;
        }
        
        /* Clear and set mode bits */
        GPIOx->MODER &= ~(0x3 << (pin_position * 2));
        GPIOx->MODER |= ((GPIO_Init->Mode & 0x3) << (pin_position * 2));
        
        /* Update PUPDR register */
        GPIOx->PUPDR &= ~(0x3 << (pin_position * 2));
        GPIOx->PUPDR |= ((GPIO_Init->Pull & 0x3) << (pin_position * 2));
        
        /* Update OSPEEDR register */
        GPIOx->OSPEEDR &= ~(0x3 << (pin_position * 2));
        GPIOx->OSPEEDR |= ((GPIO_Init->Speed & 0x3) << (pin_position * 2));
        
        /* Update AFR register for alternate function */
        if ((GPIO_Init->Mode == GPIO_MODE_AF_PP) && (pin_position < 16)) {
            uint32_t afr_index = pin_position >> 3;
            uint32_t afr_position = (pin_position & 0x07) * 4;
            
            GPIOx->AFR[afr_index] &= ~(0xF << afr_position);
            GPIOx->AFR[afr_index] |= ((GPIO_Init->Alternate & 0xF) << afr_position);
        }
    }
}

/**
 * @brief Mock HAL_GPIO_WritePin function
 */
void HAL_GPIO_WritePin(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin, GPIO_PinState PinState)
{
    mock_hal_state.hal_gpio_write_pin_call_count++;
    mock_hal_state.last_gpio_port = GPIOx;
    mock_hal_state.last_gpio_pin = GPIO_Pin;
    mock_hal_state.last_gpio_state = PinState;
    
    /* Simulate ODR register update */
    if (GPIOx != NULL) {
        if (PinState == GPIO_PIN_SET) {
            GPIOx->ODR |= GPIO_Pin;
        } else {
            GPIOx->ODR &= ~GPIO_Pin;
        }
    }
}

GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin)
{
    mock_hal_state.hal_gpio_read_pin_call_count++;
    mock_hal_state.last_gpio_port = GPIOx;
    mock_hal_state.last_gpio_pin = GPIO_Pin;
    if (GPIOx != NULL) {
        return (GPIOx->IDR & GPIO_Pin) ? GPIO_PIN_SET : GPIO_PIN_RESET;
    }
    return GPIO_PIN_RESET;
}

void HAL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin)
{
    mock_hal_state.hal_gpio_toggle_pin_call_count++;
    mock_hal_state.last_gpio_port = GPIOx;
    mock_hal_state.last_gpio_pin = GPIO_Pin;
    if (GPIOx != NULL) {
        GPIOx->ODR ^= GPIO_Pin;
    }
}
