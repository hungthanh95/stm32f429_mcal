/**
 * Simple CAN Test for STM32F429 Discovery
 * Test if CAN hardware is working properly with step-by-step debug
 */

#include "Mcu.h"
#include "Port.h"
#include "Dio.h"
#include "Can.h"
#include "stm32f4_hal.h"

/* Simple delay - more accurate */
static void delay_ms(uint32_t ms)
{
    // Use HAL_Delay if available, otherwise use loop
    HAL_Delay(ms);
}

/* Manual LED control for emergency debug */
static void emergency_led_blink(uint16_t pin, uint32_t times)
{
    // Enable GPIOG clock first
    __HAL_RCC_GPIOG_CLK_ENABLE();
    
    // Configure pin as output
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);
    
    // Blink pattern
    for(uint32_t i = 0; i < times; i++) {
        HAL_GPIO_WritePin(GPIOG, pin, GPIO_PIN_SET);
        delay_ms(200);
        HAL_GPIO_WritePin(GPIOG, pin, GPIO_PIN_RESET);
        delay_ms(200);
    }
}

int main(void)
{
    /* Emergency test - blink red LED 2 times to show we're alive */
    /* Note: HAL_Init() will be called by Mcu_Init() */
    emergency_led_blink(GPIO_PIN_14, 2); // Red LED - basic system alive
    
    /* Step 1: Initialize MCAL modules */
    
    // 1. Initialize MCU (this calls HAL_Init internally)
    Mcu_Init(&Mcu_Config);
    if (Mcu_InitClock(0) != E_OK) {
        // Clock init failed - red LED continuous blink
        while(1) {
            emergency_led_blink(GPIO_PIN_14, 1); // Red LED continuous
        }
    }
    
    // Clock success - green LED 1 blink
    emergency_led_blink(GPIO_PIN_13, 1); // Green LED - clock OK
    
    // 2. Initialize PORT
    Port_Init(&Port_Config);
    
    // PORT success - green LED 2 blinks
    emergency_led_blink(GPIO_PIN_13, 2); // Green LED - PORT OK
    
    // 3. Initialize DIO  
    Dio_Init(&Dio_Config);
    
    // Now test DIO functions - if this works, we can use Dio_WriteChannel
    Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_HIGH);
    delay_ms(500);
    Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_LOW);
    
    // 4. Initialize CAN
    Can_Init(&Can_Config);
    
    // 5. Start CAN controller
    if (Can_SetControllerMode(CAN_CONTROLLER_0, CAN_CS_STARTED) != E_OK) {
        // CAN start failed - orange LED
        while(1) {
            Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_HIGH);
            delay_ms(200);
            Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_LOW);
            delay_ms(200);
        }
    }
    
    // All init success - green LED solid
    Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_HIGH);
    delay_ms(1000);
    Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_LOW);
    
    uint32_t msgCounter = 0;
    
    while(1) {
        // Send CAN message every 500ms
        Can_PduType txPdu;
        uint8_t data[8] = {0x01, 0x02, 0x03, 0x04, 
                          (uint8_t)(msgCounter & 0xFF), 
                          (uint8_t)((msgCounter >> 8) & 0xFF),
                          (uint8_t)((msgCounter >> 16) & 0xFF),
                          (uint8_t)((msgCounter >> 24) & 0xFF)};
        
        txPdu.id = 0x123;
        txPdu.length = 8;
        txPdu.sdu = data;
        
        Std_ReturnType result = Can_Write(CAN_HTH_0, &txPdu);
        
        if(result == E_OK) {
            // TX success - blue LED blink
            Dio_WriteChannel(DIO_CHANNEL_LD6_BLUE, STD_HIGH);
            delay_ms(50);
            Dio_WriteChannel(DIO_CHANNEL_LD6_BLUE, STD_LOW);
        } else {
            // TX failed - red LED blink
            Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_HIGH);
            delay_ms(50);
            Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_LOW);
        }
        
        msgCounter++;
        
        // Main functions
        Can_MainFunction_Read();
        Can_MainFunction_Write();
        Can_MainFunction_BusOff();
        
        delay_ms(450); // Total 500ms cycle
    }
}
