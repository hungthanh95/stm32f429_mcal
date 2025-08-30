/**
 * MCU Debug Test - Step by step MCU initialization
 * Debug why MCU init fails
 */

#include "Mcu.h"
#include "Port.h"
#include "Dio.h"
#include "stm32f4_hal.h"

/* Simple delay using CPU cycles */
static void simple_delay(uint32_t count)
{
    volatile uint32_t i;
    for(i = 0; i < count; i++) {
        __NOP();
    }
}

/* Emergency LED control */
static void emergency_led_blink(uint16_t pin, uint32_t times)
{
    __HAL_RCC_GPIOG_CLK_ENABLE();
    
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);
    
    for(uint32_t i = 0; i < times; i++) {
        HAL_GPIO_WritePin(GPIOG, pin, GPIO_PIN_SET);
        simple_delay(500000);
        HAL_GPIO_WritePin(GPIOG, pin, GPIO_PIN_RESET);
        simple_delay(500000);
    }
}

int main(void)
{
    /* Step 0: Basic system alive test */
    /* Red LED 1 blink = We reached main() */
    emergency_led_blink(GPIO_PIN_14, 1);
    
    /* Step 1: Try MCU_Init (this calls HAL_Init internally) */
    Mcu_Init(&Mcu_Config);
    
    /* Green LED 1 blink = MCU_Init success */
    emergency_led_blink(GPIO_PIN_13, 1);
    
    /* Step 2: Try clock init with different configs */
    
    /* Try Config 2 first (HSI - simplest) */
    if (Mcu_InitClock(2) == E_OK) {
        /* Green LED 2 blinks = HSI clock success */
        emergency_led_blink(GPIO_PIN_13, 2);
    } else {
        /* Red LED 2 blinks = HSI clock failed */
        emergency_led_blink(GPIO_PIN_14, 2);
        
        /* Try Config 0 (HSE+PLL) */
        if (Mcu_InitClock(0) == E_OK) {
            /* Green LED 3 blinks = HSE+PLL success */
            emergency_led_blink(GPIO_PIN_13, 3);
        } else {
            /* Red LED 3 blinks = HSE+PLL failed */
            emergency_led_blink(GPIO_PIN_14, 3);
            
            /* Stuck here - all clock configs failed */
            while(1) {
                emergency_led_blink(GPIO_PIN_14, 1);
                simple_delay(1000000);
            }
        }
    }
    
    /* Step 3: Test SystemCoreClock value and HAL_Delay() */
    /* Green LED 4 blinks = About to test HAL_Delay */
    emergency_led_blink(GPIO_PIN_13, 4);
    
    /* Try simple delay first */
    simple_delay(2000000); // ~1 second
    
    /* Green LED 5 blinks = Simple delay worked */
    emergency_led_blink(GPIO_PIN_13, 5);
    
    /* Now try HAL_Delay with very short delay */
    HAL_Delay(1); // Just 1ms
    
    /* If we reach here, HAL_Delay(1) worked */
    /* Green LED 6 blinks = HAL_Delay(1) worked */
    emergency_led_blink(GPIO_PIN_13, 6);
    
    /* Try longer HAL_Delay */
    HAL_Delay(100); // 100ms
    
    /* Green LED 7 blinks = HAL_Delay(100) worked */
    emergency_led_blink(GPIO_PIN_13, 7);
    
    /* Main loop with HAL_Delay */
    uint32_t delayTest = 0;
    while(1) {
        delayTest++;
        
        if((delayTest % 2) == 0) {
            HAL_GPIO_WritePin(GPIOG, GPIO_PIN_13, GPIO_PIN_SET);
        } else {
            HAL_GPIO_WritePin(GPIOG, GPIO_PIN_13, GPIO_PIN_RESET);
        }
        
        HAL_Delay(500); // This should work now
    }
}
