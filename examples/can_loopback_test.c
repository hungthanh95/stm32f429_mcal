/**
 * CAN Loopback Test for STM32F429 Discovery
 * Test CAN driver without external transceiver
 */

#include "Mcu.h"
#include "Port.h"
#include "Dio.h"
#include "Can.h"
#include "stm32f4_hal.h"

/* External CAN handle */
extern CAN_HandleTypeDef hcan1;

/* Simple delay */
static void delay_ms(uint32_t ms)
{
    for(uint32_t i = 0; i < ms * 8000; i++) {
        __NOP();
    }
}

int main(void)
{
    /* Initialize MCAL modules */
    
    // 1. Initialize MCU
    Mcu_Init(&Mcu_Config);
    if (Mcu_InitClock(0) != E_OK) {
        // Clock init failed - red LED
        while(1) {
            // Manual GPIO toggle for debug
            GPIOG->BSRR = GPIO_PIN_14; // Red LED on
            delay_ms(100);
            GPIOG->BSRR = GPIO_PIN_14 << 16; // Red LED off  
            delay_ms(100);
        }
    }
    
    // 2. Initialize PORT
    Port_Init(&Port_Config);
    
    // 3. Initialize DIO  
    Dio_Init(&Dio_Config);
    
    // 4. Initialize CAN
    Can_Init(&Can_Config);
    
    // Set CAN to loopback mode for testing
    hcan1.Init.Mode = CAN_MODE_LOOPBACK;
    if (HAL_CAN_Init(&hcan1) != HAL_OK) {
        // CAN init failed - red + orange
        while(1) {
            Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_HIGH);
            Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_HIGH);
            delay_ms(200);
            Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_LOW);
            Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_LOW);
            delay_ms(200);
        }
    }
    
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
    
    // Success - green LED solid
    Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_HIGH);
    delay_ms(1000);
    Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_LOW);
    
    uint32_t msgCounter = 0;
    uint32_t txSuccess = 0;
    uint32_t rxSuccess = 0;
    
    while(1) {
        // Send CAN message
        CAN_TxHeaderTypeDef txHeader;
        uint8_t data[8] = {0xAA, 0xBB, 0xCC, 0xDD, 
                          (uint8_t)(msgCounter & 0xFF), 
                          (uint8_t)((msgCounter >> 8) & 0xFF),
                          0x55, 0x33};
        uint32_t txMailbox;
        
        txHeader.StdId = 0x123;
        txHeader.ExtId = 0;
        txHeader.IDE = CAN_ID_STD;
        txHeader.RTR = CAN_RTR_DATA;
        txHeader.DLC = 8;
        txHeader.TransmitGlobalTime = DISABLE;
        
        if (HAL_CAN_AddTxMessage(&hcan1, &txHeader, data, &txMailbox) == HAL_OK) {
            txSuccess++;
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
        
        // Check for received messages (in loopback mode)
        if (HAL_CAN_GetRxFifoFillLevel(&hcan1, CAN_RX_FIFO0) > 0) {
            CAN_RxHeaderTypeDef rxHeader;
            uint8_t rxData[8];
            
            if (HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &rxHeader, rxData) == HAL_OK) {
                rxSuccess++;
                // RX success - green LED blink
                Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_HIGH);
                delay_ms(100);
                Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_LOW);
            }
        }
        
        msgCounter++;
        
        // Show status every 10 messages
        if ((msgCounter % 10) == 0) {
            // Orange LED = both TX and RX working in loopback
            if (txSuccess > 0 && rxSuccess > 0) {
                Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_HIGH);
                delay_ms(200);
                Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_LOW);
            }
        }
        
        delay_ms(300);
    }
}
