/*
 * Debug Port_Init() step by step
 */

#include "stm32f4_hal.h"
#include "stm32f4xx_hal_gpio.h"
#include "stm32f4xx_hal_rcc.h"
#include "Mcu.h"

// Simple delay function
void simple_delay(uint32_t time) {
    for(uint32_t i = 0; i < time * 10000; i++) {
        volatile uint32_t dummy = i;
        dummy = dummy + 1;
    }
}

// LED functions
void led_red_on(void) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;
    GPIOG->MODER |= (1U << (14 * 2));
    GPIOG->MODER &= ~(2U << (14 * 2));
    GPIOG->ODR |= (1U << 14);
}

void led_green_on(void) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;
    GPIOG->MODER |= (1U << (13 * 2));
    GPIOG->MODER &= ~(2U << (13 * 2));
    GPIOG->ODR |= (1U << 13);
}

void led_green_off(void) {
    GPIOG->ODR &= ~(1U << 13);
}

void led_green_blink(int count) {
    for(int i = 0; i < count; i++) {
        led_green_on();
        simple_delay(300);
        led_green_off();
        simple_delay(300);
    }
}

// Test individual parts of Port_Init()
void test_gpio_clocks_enable(void) {
    // Enable GPIO clocks one by one and see which one hangs
    __HAL_RCC_GPIOA_CLK_ENABLE();
    led_green_blink(1); // Signal: GPIOA enabled
    
    __HAL_RCC_GPIOB_CLK_ENABLE();
    led_green_blink(1); // Signal: GPIOB enabled
    
    __HAL_RCC_GPIOC_CLK_ENABLE();
    led_green_blink(1); // Signal: GPIOC enabled
    
    __HAL_RCC_GPIOD_CLK_ENABLE();
    led_green_blink(1); // Signal: GPIOD enabled
    
    __HAL_RCC_GPIOE_CLK_ENABLE();
    led_green_blink(1); // Signal: GPIOE enabled
    
    __HAL_RCC_GPIOF_CLK_ENABLE();
    led_green_blink(1); // Signal: GPIOF enabled
    
    __HAL_RCC_GPIOG_CLK_ENABLE();
    led_green_blink(1); // Signal: GPIOG enabled
    
    __HAL_RCC_GPIOH_CLK_ENABLE();
    led_green_blink(1); // Signal: GPIOH enabled
    
    __HAL_RCC_GPIOI_CLK_ENABLE();
    led_green_blink(1); // Signal: GPIOI enabled
    
    // All clocks enabled - long blink
    led_green_on();
    simple_delay(1000);
    led_green_off();
}

void test_simple_gpio_init(void) {
    // Test simple GPIO init using HAL functions
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    // Try to initialize just LED pins using HAL
    GPIO_InitStruct.Pin = GPIO_PIN_13 | GPIO_PIN_14;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    
    HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);
    
    // If we reach here, HAL_GPIO_Init worked
    led_green_blink(2);
}

int main(void)
{
    // Initialize HAL
    HAL_Init();
    
    // Step 1: Start indicator
    led_red_on();
    simple_delay(200);
    
    // Step 2: Test MCU functions
    Mcu_Init(NULL);
    led_green_blink(1); // Signal: Mcu_Init OK
    
    Mcu_InitClock(MCU_CLK_SRC_HSI);
    led_green_blink(1); // Signal: Mcu_InitClock OK
    
    // Step 3: Test GPIO clock enable step by step
    test_gpio_clocks_enable();
    
    // Step 4: Test simple GPIO init
    test_simple_gpio_init();
    
    // Step 5: If we reach here, everything worked
    // Continuous green LED
    led_green_on();
    
    // Main loop
    while(1) {
        simple_delay(1000);
    }
    
    return 0;
}
