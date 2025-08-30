/**
 * STM32F4 AUTOSAR MCAL - DIO Driver Implementation
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * STM32F429 Discovery Board DIO Driver based on AUTOSAR principles
 * Reference: AUTOSAR SWS DIO Driver R19-11
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include "Dio.h"
#include "Port.h"

#ifdef UNIT_TEST_BUILD
#include "mock_stm32f4_hal.h"
#else
#include "stm32f4_hal.h"
#endif

/* ================================ [ MACROS    ] ============================================== */

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */
static GPIO_TypeDef* Dio_GetGpioBase(Dio_PortType portId);
static uint32_t Dio_GetGpioPin(uint8_t pinId);

/* ================================ [ DATAS     ] ============================================== */
static Dio_StatusType dioStatus = DIO_UNINIT;

/* DIO Channel Configuration for STM32F429 Discovery Board */
static const Dio_ChannelConfigType dioChannels[] = {
    /* LED Channels - STM32F429 Discovery only has 2 LEDs */
    { .channelId = DIO_CHANNEL_LD4_GREEN,  .portId = PORT_G, .pinId = 13 },   /* LD4 Green */
    { .channelId = DIO_CHANNEL_LD3_ORANGE, .portId = PORT_G, .pinId = 14 },   /* LD3 Red (mapped as orange) */
    { .channelId = DIO_CHANNEL_LD5_RED,    .portId = PORT_G, .pinId = 14 },   /* LD5 Red (same as LD3) */
    { .channelId = DIO_CHANNEL_LD6_BLUE,   .portId = PORT_G, .pinId = 13 },   /* LD6 Blue (mapped to green for test) */
    
    /* Button Channel */
    { .channelId = DIO_CHANNEL_USER_BUTTON, .portId = PORT_A, .pinId = 0 },    /* User Button */
    
    /* General Purpose Digital IO Channels */
    { .channelId = DIO_CHANNEL_PA1,        .portId = PORT_A, .pinId = 1 },
    { .channelId = DIO_CHANNEL_PA2,        .portId = PORT_A, .pinId = 2 },
    { .channelId = DIO_CHANNEL_PA3,        .portId = PORT_A, .pinId = 3 },
    { .channelId = DIO_CHANNEL_PB0,        .portId = PORT_B, .pinId = 0 },
    { .channelId = DIO_CHANNEL_PB1,        .portId = PORT_B, .pinId = 1 },
    { .channelId = DIO_CHANNEL_PC0,        .portId = PORT_C, .pinId = 0 },
    { .channelId = DIO_CHANNEL_PC1,        .portId = PORT_C, .pinId = 1 }
};

const Dio_ConfigType Dio_Config = {
    .channels = dioChannels,
    .numOfChannels = sizeof(dioChannels) / sizeof(dioChannels[0])
};

/* ================================ [ LOCALS    ] ============================================== */

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Initialize DIO driver
 * @param ConfigPtr Pointer to DIO configuration
 */
void Dio_Init(const Dio_ConfigType *ConfigPtr)
{
    if (ConfigPtr == NULL) {
        return;
    }
    
    /* DIO driver is initialized through PORT driver */
    /* Just mark as initialized */
    dioStatus = DIO_INIT;
}

/**
 * @brief Read DIO channel
 * @param ChannelId Channel ID
 * @return Channel level (STD_LOW/STD_HIGH)
 */
Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId)
{
    if (dioStatus != DIO_INIT) {
        return STD_LOW;
    }
    
    if (ChannelId >= Dio_Config.numOfChannels) {
        return STD_LOW;
    }
    
    const Dio_ChannelConfigType *channelConfig = &Dio_Config.channels[ChannelId];
    GPIO_TypeDef *gpioBase = Dio_GetGpioBase(channelConfig->portId);
    uint32_t gpioPin = Dio_GetGpioPin(channelConfig->pinId);
    
    if (gpioBase != NULL) {
        GPIO_PinState pinState = HAL_GPIO_ReadPin(gpioBase, gpioPin);
        return (pinState == GPIO_PIN_SET) ? STD_HIGH : STD_LOW;
    }
    
    return STD_LOW;
}

/**
 * @brief Write DIO channel
 * @param ChannelId Channel ID
 * @param Level Channel level (STD_LOW/STD_HIGH)
 */
void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level)
{
    if (dioStatus != DIO_INIT) {
        return;
    }
    
    if (ChannelId >= Dio_Config.numOfChannels) {
        return;
    }
    
    if ((Level != STD_LOW) && (Level != STD_HIGH)) {
        return;
    }
    
    const Dio_ChannelConfigType *channelConfig = &Dio_Config.channels[ChannelId];
    GPIO_TypeDef *gpioBase = Dio_GetGpioBase(channelConfig->portId);
    uint32_t gpioPin = Dio_GetGpioPin(channelConfig->pinId);
    
    if (gpioBase != NULL) {
        GPIO_PinState pinState = (Level == STD_HIGH) ? GPIO_PIN_SET : GPIO_PIN_RESET;
        HAL_GPIO_WritePin(gpioBase, gpioPin, pinState);
    }
}

/**
 * @brief Read DIO port
 * @param PortId Port ID
 * @return Port level
 */
Dio_PortLevelType Dio_ReadPort(Dio_PortType PortId)
{
    if (dioStatus != DIO_INIT) {
        return 0;
    }
    
    GPIO_TypeDef *gpioBase = Dio_GetGpioBase(PortId);
    
    if (gpioBase != NULL) {
        return (Dio_PortLevelType)gpioBase->IDR;
    }
    
    return 0;
}

/**
 * @brief Write DIO port
 * @param PortId Port ID
 * @param Level Port level
 */
void Dio_WritePort(Dio_PortType PortId, Dio_PortLevelType Level)
{
    if (dioStatus != DIO_INIT) {
        return;
    }
    
    GPIO_TypeDef *gpioBase = Dio_GetGpioBase(PortId);
    
    if (gpioBase != NULL) {
        gpioBase->ODR = (uint32_t)Level;
    }
}

/**
 * @brief Read DIO channel group
 * @param ChannelGroupIdPtr Pointer to channel group
 * @return Channel group level
 */
Dio_PortLevelType Dio_ReadChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr)
{
    if (dioStatus != DIO_INIT) {
        return 0;
    }
    
    if (ChannelGroupIdPtr == NULL) {
        return 0;
    }
    
    GPIO_TypeDef *gpioBase = Dio_GetGpioBase(ChannelGroupIdPtr->port);
    
    if (gpioBase != NULL) {
        uint32_t portValue = gpioBase->IDR;
        portValue = (portValue & ChannelGroupIdPtr->mask) >> ChannelGroupIdPtr->offset;
        return (Dio_PortLevelType)portValue;
    }
    
    return 0;
}

/**
 * @brief Write DIO channel group
 * @param ChannelGroupIdPtr Pointer to channel group
 * @param Level Channel group level
 */
void Dio_WriteChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr, Dio_PortLevelType Level)
{
    if (dioStatus != DIO_INIT) {
        return;
    }
    
    if (ChannelGroupIdPtr == NULL) {
        return;
    }
    
    GPIO_TypeDef *gpioBase = Dio_GetGpioBase(ChannelGroupIdPtr->port);
    
    if (gpioBase != NULL) {
        uint32_t portValue = gpioBase->ODR;
        uint32_t newValue = ((uint32_t)Level << ChannelGroupIdPtr->offset) & ChannelGroupIdPtr->mask;
        
        /* Clear the bits in the mask and set the new value */
        portValue = (portValue & ~ChannelGroupIdPtr->mask) | newValue;
        gpioBase->ODR = portValue;
    }
}

/**
 * @brief Flip DIO channel
 * @param ChannelId Channel ID
 * @return Previous channel level
 */
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId)
{
    if (dioStatus != DIO_INIT) {
        return STD_LOW;
    }
    
    if (ChannelId >= Dio_Config.numOfChannels) {
        return STD_LOW;
    }
    
    const Dio_ChannelConfigType *channelConfig = &Dio_Config.channels[ChannelId];
    GPIO_TypeDef *gpioBase = Dio_GetGpioBase(channelConfig->portId);
    uint32_t gpioPin = Dio_GetGpioPin(channelConfig->pinId);
    
    if (gpioBase != NULL) {
        /* Read current state */
        GPIO_PinState currentState = HAL_GPIO_ReadPin(gpioBase, gpioPin);
        
        /* Flip the pin */
        HAL_GPIO_TogglePin(gpioBase, gpioPin);
        
        /* Return previous state */
        return (currentState == GPIO_PIN_SET) ? STD_HIGH : STD_LOW;
    }
    
    return STD_LOW;
}

/* ================================ [ LOCALS    ] ============================================== */

/**
 * @brief Get GPIO base address from port ID
 * @param portId Port ID
 * @return GPIO base address
 */
static GPIO_TypeDef* Dio_GetGpioBase(Dio_PortType portId)
{
    switch (portId) {
        case PORT_A: return GPIOA;
        case PORT_B: return GPIOB;
        case PORT_C: return GPIOC;
        case PORT_D: return GPIOD;
        case PORT_E: return GPIOE;
        case PORT_F: return GPIOF;
        case PORT_G: return GPIOG;
        case PORT_H_ID: return GPIOH;
        case PORT_I_ID: return GPIOI;
        default: return NULL;
    }
}

/**
 * @brief Get GPIO pin mask from pin ID
 * @param pinId Pin ID (0-15)
 * @return GPIO pin mask
 */
static uint32_t Dio_GetGpioPin(uint8_t pinId)
{
    return (1U << pinId);
}
