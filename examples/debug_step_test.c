/*
 * Debug step by step - where exactly is the issue?
 */

#include "stm32f4_hal.h"
#include "Mcu.h"
#include "Port.h"
#include "Dio.h"
#include "Can.h"

// Simple delay function - proven to work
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

void led_red_off(void) {
    GPIOG->ODR &= ~(1U << 14);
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

void led_blink(int color, int count) {
    for(int i = 0; i < count; i++) {
        if(color == 0) {  // Red
            led_red_on();
            simple_delay(100);
            led_red_off();
            simple_delay(50);
        } else {  // Green
            led_green_on();
            simple_delay(100);
            led_green_off();
            simple_delay(50);
        }
    }
}

int main(void)
{
    // Initialize HAL
    HAL_Init();
    
    // Step 1: Start
    led_blink(0, 1);  // Red 1 blink: Start
    simple_delay(200);
    
    // Step 2: Test before MCU init
    led_blink(1, 1);  // Green 1 blink: HAL_Init OK
    simple_delay(200);
    
    // Step 3: Try MCU_Init
    led_blink(1, 2);  // Green 2 blinks: About to call Mcu_Init
    simple_delay(200);
    
    Mcu_Init(NULL);
    
    // Step 4: MCU init completed
    led_blink(1, 3);  // Green 3 blinks: Mcu_Init completed
    simple_delay(200);
    
    // Step 5: Try MCU clock init  
    led_blink(1, 4);  // Green 4 blinks: About to call Mcu_InitClock
    simple_delay(200);
    
    Mcu_InitClock(MCU_CLK_SRC_HSI);
    
    // Step 6: Clock init completed
    led_blink(1, 5);  // Green 5 blinks: Mcu_InitClock completed
    simple_delay(200);
    
    // Step 7: Try Port_Init - this might be the problem
    led_blink(1, 6);  // Green 6 blinks: About to call Port_Init
    simple_delay(200);
    
    Port_Init(NULL);
    
    // Step 8: Port_Init completed
    led_blink(1, 7);  // Green 7 blinks: Port_Init completed
    simple_delay(200);
    
    // Step 9: Try Dio_Init
    led_blink(1, 8);  // Green 8 blinks: About to call Dio_Init
    simple_delay(200);
    
    Dio_Init(NULL);
    
    // Step 10: Dio_Init completed
    led_blink(1, 9);  // Green 9 blinks: Dio_Init completed
    simple_delay(200);
    
    // Step 11: Try Can_Init
    led_blink(1, 10);  // Green 10 blinks: About to call Can_Init
    simple_delay(200);
    
    Can_Init(NULL);
    
    // Step 12: Can_Init completed
    led_blink(0, 10);  // Red 10 blinks: Can_Init completed (use red to distinguish)
    simple_delay(200);
    
    // All tests passed - continuous green LED
    led_green_on();
    
    // Main loop
    while(1) {
        simple_delay(1000);
    }
    
    return 0;
}
