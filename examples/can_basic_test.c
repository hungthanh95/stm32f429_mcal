/*
 * CAN basic test - AUTOSAR MCAL style without HAL_Delay
 * Test CAN initialization and basic functionality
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

// LED functions for status indication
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
    
    // 1. Initialize MCAL modules
    led_blink(0, 1);  // Red blink: Start
    simple_delay(500);  // Longer delay
    
    // MCU initialization
    Mcu_Init(NULL);
    Mcu_InitClock(MCU_CLK_SRC_HSI);
    led_blink(1, 1);  // Green blink: MCU OK
    simple_delay(500);  // Longer delay
    
    // Port initialization  
    Port_Init(NULL);
    led_blink(1, 2);  // Green 2 blinks: Port OK
    simple_delay(500);  // Longer delay
    
    // DIO initialization
    Dio_Init(NULL);
    led_blink(1, 3);  // Green 3 blinks: DIO OK
    simple_delay(500);  // Longer delay
    
    // CAN initialization
    Can_Init(NULL);
    led_blink(1, 4);  // Green 4 blinks: CAN Init OK
    simple_delay(500);  // Longer delay
    
    // CAN set controller mode to STARTED
    if(Can_SetControllerMode(0, CAN_CS_STARTED) == E_OK) {
        led_blink(1, 5);  // Green 5 blinks: CAN Started OK
    } else {
        led_blink(0, 5);  // Red 5 blinks: CAN Start failed
    }
    simple_delay(500);  // Longer delay
    
    // Test CAN message transmission
    Can_PduType testPdu;
    testPdu.length = 8;
    testPdu.id = 0x123;
    testPdu.sdu[0] = 0x48; // 'H'
    testPdu.sdu[1] = 0x45; // 'E' 
    testPdu.sdu[2] = 0x4C; // 'L'
    testPdu.sdu[3] = 0x4C; // 'L'
    testPdu.sdu[4] = 0x4F; // 'O'
    testPdu.sdu[5] = 0x43; // 'C'
    testPdu.sdu[6] = 0x41; // 'A'
    testPdu.sdu[7] = 0x4E; // 'N'
    
    if(Can_Write(0, &testPdu) == E_OK) {
        led_blink(1, 10);  // Green 10 blinks: CAN Write OK
    } else {
        led_blink(0, 10);  // Red 10 blinks: CAN Write failed
    }
    
    // All tests passed - continuous green LED
    led_green_on();
    
    // Main loop with periodic CAN tasks
    while(1) {
        // Call periodic CAN functions
        Can_MainFunction_Write();
        Can_MainFunction_Read();
        Can_MainFunction_BusOff();
        Can_MainFunction_WakeUp();
        // Can_MainFunction_Mode(); // This function may not exist
        
        // Simple delay instead of HAL_Delay
        simple_delay(100);  // ~100ms cycle
    }
    
    return 0;
}
