/**
 * STM32F4 AUTOSAR MCAL - Basic CAN Demo
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Simple demo showing CAN communication with LED control
 * Board: STM32F429 Discovery
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include "Mcu.h"
#include "Port.h"
#include "Dio.h"
#include "Can.h"
#include "stm32f4_hal.h"

/* ================================ [ MACROS    ] ============================================== */
#define DEMO_CAN_ID_BUTTON_STATUS       0x100
#define DEMO_CAN_ID_LED_CONTROL         0x101
#define DEMO_DELAY_MS                   10

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */
static void Demo_Delay(uint32_t ms);
static void Demo_ProcessButton(void);
static void Demo_ProcessCanReception(void);
static void Demo_SendCanMessage(uint32_t id, uint8_t *data, uint8_t length);

/* ================================ [ DATAS     ] ============================================== */
static uint8_t lastButtonState = 0;
static uint32_t ledBlinkCounter = 0;

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Main application entry point
 */
int main(void)
{
    /* Initialize MCAL modules */
    
    // 1. Initialize MCU with default 100MHz configuration
    Mcu_Init(&Mcu_Config);
    if (Mcu_InitClock(0) != E_OK) {
        // Clock initialization failed
        while(1);
    }
    
    // 2. Initialize PORT driver (configures all pins)
    Port_Init(&Port_Config);
    
    // 3. Initialize DIO driver
    Dio_Init(&Dio_Config);
    
    // 4. Initialize CAN driver
    Can_Init(&Can_Config);
    
    // 5. Start CAN controller
    if (Can_SetControllerMode(CAN_CONTROLLER_0, CAN_CS_STARTED) != E_OK) {
        // CAN start failed - indicate with red LED
        Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_HIGH);
        while(1);
    }
    
    // Startup indication - blink green LED 3 times
    for(int i = 0; i < 3; i++) {
        Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_HIGH);
        Demo_Delay(200);
        Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_LOW);
        Demo_Delay(200);
    }
    
    /* Main application loop */
    while(1)
    {
        // Process user button input
        Demo_ProcessButton();
        
        // Process CAN reception
        Demo_ProcessCanReception();
        
        // Blink blue LED as heartbeat
        ledBlinkCounter++;
        if(ledBlinkCounter >= 100) { // Every 1 second
            Dio_FlipChannel(DIO_CHANNEL_LD6_BLUE);
            ledBlinkCounter = 0;
        }
        
        // Process CAN main functions
        Can_MainFunction_Read();
        Can_MainFunction_Write();
        Can_MainFunction_BusOff();
        
        Demo_Delay(DEMO_DELAY_MS);
    }
}

/* ================================ [ LOCALS    ] ============================================== */

/**
 * @brief Simple delay function
 * @param ms Delay in milliseconds (approximate)
 */
static void Demo_Delay(uint32_t ms)
{
    HAL_Delay(ms);
}

/**
 * @brief Process user button and send CAN message on press
 */
static void Demo_ProcessButton(void)
{
    uint8_t currentButtonState = Dio_ReadChannel(DIO_CHANNEL_USER_BUTTON);
    
    // Detect button press (rising edge)
    if(currentButtonState == STD_HIGH && lastButtonState == STD_LOW) {
        // Button pressed - turn on orange LED
        Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_HIGH);
        
        // Send CAN message indicating button press
        uint8_t data[2] = {0x01, 0xAA}; // Button pressed indicator
        Demo_SendCanMessage(DEMO_CAN_ID_BUTTON_STATUS, data, 2);
    }
    // Detect button release (falling edge)
    else if(currentButtonState == STD_LOW && lastButtonState == STD_HIGH) {
        // Button released - turn off orange LED
        Dio_WriteChannel(DIO_CHANNEL_LD3_ORANGE, STD_LOW);
        
        // Send CAN message indicating button release
        uint8_t data[2] = {0x00, 0x55}; // Button released indicator
        Demo_SendCanMessage(DEMO_CAN_ID_BUTTON_STATUS, data, 2);
    }
    
    lastButtonState = currentButtonState;
}

/**
 * @brief Process received CAN messages
 */
static void Demo_ProcessCanReception(void)
{
    // This function would be called from CAN RX interrupt
    // or from Can_MainFunction_Read() when message is received
    
    // For demo purposes, we'll implement a simple LED control protocol:
    // CAN ID 0x101: LED Control
    //   Data[0]: LED ID (0=Green, 1=Orange, 2=Red, 3=Blue)
    //   Data[1]: State (0=OFF, 1=ON, 2=TOGGLE)
    
    // Note: In a real implementation, this would be handled by
    // a proper CAN interface layer with callback functions
}

/**
 * @brief Send CAN message
 * @param id CAN message ID
 * @param data Pointer to data buffer
 * @param length Data length (0-8)
 */
static void Demo_SendCanMessage(uint32_t id, uint8_t *data, uint8_t length)
{
    Can_PduType txPdu;
    txPdu.id = id;
    txPdu.length = length;
    txPdu.sdu = data;
    
    Std_ReturnType result = Can_Write(CAN_HTH_0, &txPdu);
    
    if(result == E_OK) {
        // Message queued successfully
        // Green LED brief flash to indicate TX
        Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_HIGH);
        Demo_Delay(50);
        Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_LOW);
    }
    else if(result == CAN_BUSY) {
        // CAN busy - could retry later
        // Brief red LED flash to indicate busy
        Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_HIGH);
        Demo_Delay(20);
        Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_LOW);
    }
}

/**
 * @brief Demo Error Handler 
 */
void Demo_Error_Handler(void)
{
    /* Turn on red LED and halt */
    Dio_WriteChannel(DIO_CHANNEL_LD5_RED, STD_HIGH);
    __disable_irq();
    while (1)
    {
    }
}

/**
 * @brief System Clock Configuration
 * Note: This is handled by Mcu_InitClock() in AUTOSAR implementation
 */
void SystemClock_Config(void)
{
    // Clock configuration is handled by MCU driver
    // This function can be empty or used for additional setup
}
