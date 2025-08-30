/**
 * STM32F4 AUTOSAR MCAL - DIO Driver Header
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * STM32F429 Discovery Board DIO Driver Header based on AUTOSAR principles
 * Reference: AUTOSAR SWS DIO Driver R19-11
 */
#ifndef DIO_H
#define DIO_H

/* ================================ [ INCLUDES  ] ============================================== */
#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ================================ [ MACROS    ] ============================================== */
/* Module ID for DIO */
#define MODULE_ID_DIO                   103U

/* DIO Error Codes */
#define DIO_E_PARAM_INVALID_CHANNEL_ID  0x0AU
#define DIO_E_PARAM_INVALID_PORT_ID     0x14U
#define DIO_E_PARAM_INVALID_GROUP       0x1FU
#define DIO_E_PARAM_POINTER             0x20U

/* DIO Channel IDs for STM32F429 Discovery Board */
typedef enum {
    /* LED Channels */
    DIO_CHANNEL_LD4_GREEN = 0,      /* PD12 - LD4 Green LED */
    DIO_CHANNEL_LD3_ORANGE,         /* PD13 - LD3 Orange LED */
    DIO_CHANNEL_LD5_RED,            /* PD14 - LD5 Red LED */
    DIO_CHANNEL_LD6_BLUE,           /* PD15 - LD6 Blue LED */
    
    /* Button Channel */
    DIO_CHANNEL_USER_BUTTON,        /* PA0 - User Button B1 */
    
    /* General Purpose Digital IO Channels */
    DIO_CHANNEL_PA1,                /* PA1 */
    DIO_CHANNEL_PA2,                /* PA2 */
    DIO_CHANNEL_PA3,                /* PA3 */
    DIO_CHANNEL_PB0,                /* PB0 */
    DIO_CHANNEL_PB1,                /* PB1 */
    DIO_CHANNEL_PC0,                /* PC0 */
    DIO_CHANNEL_PC1,                /* PC1 */
    
    DIO_CHANNEL_MAX
} Dio_ChannelIdType;

/* Invalid channel definition */
#define DIO_INVALID_CHANNEL             ((Dio_ChannelType)0xFFFF)

/* ================================ [ TYPES     ] ============================================== */
typedef enum {
    DIO_UNINIT = 0,
    DIO_INIT
} Dio_StatusType;

typedef uint16_t Dio_ChannelType;
typedef uint32_t Dio_PortType;
typedef uint8_t Dio_LevelType;
typedef uint32_t Dio_PortLevelType;

typedef struct {
    uint32_t mask;
    uint8_t offset;
    Dio_PortType port;
} Dio_ChannelGroupType;

typedef struct {
    Dio_ChannelType channelId;
    Dio_PortType portId;
    uint8_t pinId;
} Dio_ChannelConfigType;

typedef struct {
    const Dio_ChannelConfigType *channels;
    uint16_t numOfChannels;
} Dio_ConfigType;

/* ================================ [ DECLARES  ] ============================================== */
extern const Dio_ConfigType Dio_Config;

/* ================================ [ DATAS     ] ============================================== */

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Initialize DIO driver
 * @param ConfigPtr Pointer to DIO configuration
 */
void Dio_Init(const Dio_ConfigType *ConfigPtr);

/**
 * @brief Read DIO channel
 * @param ChannelId Channel ID
 * @return Channel level (STD_LOW/STD_HIGH)
 */
Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId);

/**
 * @brief Write DIO channel
 * @param ChannelId Channel ID
 * @param Level Channel level (STD_LOW/STD_HIGH)
 */
void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level);

/**
 * @brief Read DIO port
 * @param PortId Port ID
 * @return Port level
 */
Dio_PortLevelType Dio_ReadPort(Dio_PortType PortId);

/**
 * @brief Write DIO port
 * @param PortId Port ID
 * @param Level Port level
 */
void Dio_WritePort(Dio_PortType PortId, Dio_PortLevelType Level);

/**
 * @brief Read DIO channel group
 * @param ChannelGroupIdPtr Pointer to channel group
 * @return Channel group level
 */
Dio_PortLevelType Dio_ReadChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr);

/**
 * @brief Write DIO channel group
 * @param ChannelGroupIdPtr Pointer to channel group
 * @param Level Channel group level
 */
void Dio_WriteChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr, Dio_PortLevelType Level);

/**
 * @brief Flip DIO channel
 * @param ChannelId Channel ID
 * @return Previous channel level
 */
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId);

#ifdef __cplusplus
}
#endif

#endif /* DIO_H */
