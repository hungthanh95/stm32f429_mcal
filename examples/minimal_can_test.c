/*
 * Minimal CAN test - isolate the crashing function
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

void led_green_on(void) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;
    GPIOG->MODER |= (1U << (13 * 2));
    GPIOG->MODER &= ~(2U << (13 * 2));
    GPIOG->ODR |= (1U << 13);
}

void led_green_off(void) {
    GPIOG->ODR &= ~(1U << 13);
}

int main(void)
{
    // Step 1: Start indicator (before HAL_Init to isolate the issue)
    led_red_on();
    simple_delay(20);  // Keep red LED on for 2 seconds instead of 10
    
    // Step 2: Test basic MCU functions only
    Mcu_Init(NULL);
    
    // If we reach here, blink green once
    led_green_on();
    simple_delay(20);
    led_green_off();
    simple_delay(20);
    
    // Debug Mcu_InitClock step by step
    // First test: just call Mcu_InitClock but catch any crash
    led_green_on();
    simple_delay(20);  // Signal: About to call Mcu_InitClock
    led_green_off();
    simple_delay(20);
    
    // Call it but in a way that if it crashes, we know where
    Mcu_InitClock(MCU_CLK_SRC_HSI);
    
    // CRITICAL: Add shorter delay with visual feedback
    // Clock domains need time to stabilize before peripheral access
    led_green_on();
    simple_delay(20);  // Visual feedback during delay
    led_green_off();
    simple_delay(20);
    led_green_on();
    simple_delay(20);  // Total ~600ms stabilization
    led_green_off();
    simple_delay(200);
    
    // Skip HAL_Init() - it might conflict with our custom clock config
    // Go directly to AUTOSAR MCAL drivers
    
    // If we reach here, blink green twice (clock stabilized)
    led_green_on();
    simple_delay(20);
    led_green_off();
    simple_delay(20);
    led_green_on();
    simple_delay(20);
    led_green_off();
    simple_delay(20);
    
    // Step 3: Manual minimal GPIO setup instead of Port_Init
    // Signal: About to do manual GPIO setup
    led_green_on();
    simple_delay(100);
    led_green_off();
    simple_delay(100);
    led_green_on();
    simple_delay(100);
    led_green_off();
    simple_delay(100);
    led_green_on();
    simple_delay(100);
    led_green_off();
    simple_delay(100);
    
    // Try minimal GPIO setup using direct register access (no HAL)
    // Enable GPIOG clock manually
    *((volatile uint32_t*)0x40023830) |= (1 << 6);  // RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN
    
    // If we reach here, manual GPIO clock enable worked - blink 4 times
    for(int i = 0; i < 4; i++) {
        led_green_on();
        simple_delay(200);
        led_green_off();
        simple_delay(200);
    }
    
    // If we reach here, blink green 4 times
    for(int i = 0; i < 4; i++) {
        led_green_on();
        simple_delay(200);
        led_green_off();
        simple_delay(200);
    }
    
    // Step 4: Now test Port_Init (should work now that clocks are stable)
    Port_Init(NULL);
    
    // If we reach here, blink green 5 times
    for(int i = 0; i < 5; i++) {
        led_green_on();
        simple_delay(200);
        led_green_off();
        simple_delay(200);
    }
    
    // Step 5: Test Dio_Init
    Dio_Init(NULL);
    
    // If we reach here, blink green 6 times  
    for(int i = 0; i < 6; i++) {
        led_green_on();
        simple_delay(200);
        led_green_off();
        simple_delay(200);
    }
    
    // Step 6: Test Can_Init - this is our final goal
    Can_Init(NULL);
    
    // If we reach here, blink green 7 times
    for(int i = 0; i < 7; i++) {
        led_green_on();
        simple_delay(200);
        led_green_off();
        simple_delay(200);
    }
    
    // All tests passed - continuous green LED
    led_green_on();
    
    // Main loop
    while(1) {
        simple_delay(1000);
    }
    
    return 0;
}
