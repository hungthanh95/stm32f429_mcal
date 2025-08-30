/**
 * Simple LED Test for STM32F429 Discovery
 * Test each LED individually to verify GPIO configuration
 */

#include "Mcu.h"
#include "Port.h"
#include "Dio.h"
#include "stm32f4_hal.h"

/* Simple delay */
static void delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}

/* Emergency LED control using direct GPIO access */
static void test_gpio_direct(void)
{
    // Enable GPIOG clock
    __HAL_RCC_GPIOG_CLK_ENABLE();
    
    // Configure all LED pins as output
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_13 | GPIO_PIN_14; // PG13, PG14
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);
    
    // Test each LED with direct GPIO
    for(int i = 0; i < 5; i++) {
        // Green LED (PG13)
        HAL_GPIO_WritePin(GPIOG, GPIO_PIN_13, GPIO_PIN_SET);
        delay_ms(200);
        HAL_GPIO_WritePin(GPIOG, GPIO_PIN_13, GPIO_PIN_RESET);
        delay_ms(200);
        
        // Red LED (PG14)  
        HAL_GPIO_WritePin(GPIOG, GPIO_PIN_14, GPIO_PIN_SET);
        delay_ms(200);
        HAL_GPIO_WritePin(GPIOG, GPIO_PIN_14, GPIO_PIN_RESET);
        delay_ms(200);
    }
}

int main(void)
{
    /* Step 1: Basic HAL init and direct GPIO test */
    HAL_Init();
    
    // Test GPIO directly first (should work regardless of MCAL)
    test_gpio_direct();
    
    /* Step 2: MCAL initialization */
    
    // MCU init
    Mcu_Init(&Mcu_Config);
    if (Mcu_InitClock(0) != E_OK) {
        // Clock failed - blink red LED fast
        while(1) {
            HAL_GPIO_WritePin(GPIOG, GPIO_PIN_14, GPIO_PIN_SET);
            delay_ms(100);
            HAL_GPIO_WritePin(GPIOG, GPIO_PIN_14, GPIO_PIN_RESET);
            delay_ms(100);
        }
    }
    
    // PORT init
    Port_Init(&Port_Config);
    
    // DIO init
    Dio_Init(&Dio_Config);
    
    /* Step 3: Test MCAL DIO functions */
    
    // Test DIO channel IDs and mapping
    uint8_t step = 0;
    
    while(1) {
        step++;
        
        switch(step % 6) {
            case 0:
                // All LEDs off
                Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_LOW);
                Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_LOW);
                Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_LOW);
                break;
                
            case 1:
                // Green LED only
                Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_HIGH);
                Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_LOW);
                Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_LOW);
                break;
                
            case 2:
                // Orange/Red LED only (should be same as LD5)
                Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_LOW);
                Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_HIGH);
                Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_LOW);
                break;
                
            case 3:
                // Red LED only
                Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_LOW);
                Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_LOW);
                Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_HIGH);
                break;
                
            case 4:
                // Green + Red
                Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_HIGH);
                Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_LOW);
                Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_HIGH);
                break;
                
            case 5:
                // All LEDs on
                Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_HIGH);
                Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_HIGH);
                Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_HIGH);
                break;
        }
        
        delay_ms(500);
    }
}
