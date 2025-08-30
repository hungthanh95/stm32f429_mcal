/*
 * Simple delay test - like the CAN sample
 * No HAL_Delay(), just direct register access
 */

#include "stm32f4_hal.h"
#include "Mcu.h"

// Simple delay function like in CAN sample - much longer
void simple_delay(uint32_t time) {
    for(uint32_t i = 0; i < time * 10000; i++) {
        // Add some operations to prevent optimization
        volatile uint32_t dummy = i;
        dummy = dummy + 1;
    }
}

// Emergency LED functions for debugging
void emergency_led_red_on(void) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;  // Enable GPIOG clock
    GPIOG->MODER |= (1U << (14 * 2));     // Set PG14 as output
    GPIOG->MODER &= ~(2U << (14 * 2));    // Clear upper bit
    GPIOG->ODR |= (1U << 14);             // Turn on red LED
}

void emergency_led_red_off(void) {
    GPIOG->ODR &= ~(1U << 14);            // Turn off red LED
}

void emergency_led_green_on(void) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;  // Enable GPIOG clock
    GPIOG->MODER |= (1U << (13 * 2));     // Set PG13 as output
    GPIOG->MODER &= ~(2U << (13 * 2));    // Clear upper bit
    GPIOG->ODR |= (1U << 13);             // Turn on green LED
}

void emergency_led_green_off(void) {
    GPIOG->ODR &= ~(1U << 13);            // Turn off green LED
}

void emergency_led_blink_pattern(int led_color, int blink_count) {
    for(int i = 0; i < blink_count; i++) {
        if(led_color == 0) {  // Red
            emergency_led_red_on();
            simple_delay(100);  // Very long on
            emergency_led_red_off();
            simple_delay(50);   // Long off
        } else {  // Green
            emergency_led_green_on();
            simple_delay(100);  // Very long on
            emergency_led_green_off();
            simple_delay(50);   // Long off
        }
    }
}

int main(void)
{
    // Initialize HAL - this sets up SysTick with HSI (16MHz)
    HAL_Init();
    
    // First test - just blink red LED to confirm GPIO working
    for(int i = 0; i < 10; i++) {
        emergency_led_red_on();
        simple_delay(50);   // Very long delay
        emergency_led_red_off(); 
        simple_delay(50);   // Very long delay
    }
    
    // If we reach here, GPIO and delay are working
    // Now test our MCAL
    
    // 1 blink red = main reached
    emergency_led_blink_pattern(0, 1);  // Red LED, 1 blink
    simple_delay(100);  // Very long pause
    
    // Initialize our MCU module
    Mcu_Init(NULL);
    
    // 1 blink green = MCU_Init OK
    emergency_led_blink_pattern(1, 1);  // Green LED, 1 blink  
    simple_delay(100);  // Very long pause
    
    // Test HSI clock config
    Mcu_InitClock(MCU_CLK_SRC_HSI);
    
    // 2 blinks green = HSI clock OK
    emergency_led_blink_pattern(1, 2);  // Green LED, 2 blinks
    simple_delay(100);  // Very long pause
    
    // All tests passed - continuous green LED
    emergency_led_green_on();
    
    // Main loop
    while(1) {
        // Nothing - just keep green LED on
        simple_delay(1000);
    }
    
    return 0;
}
