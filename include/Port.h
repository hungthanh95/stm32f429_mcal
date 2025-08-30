/**
 * STM32F4 AUTOSAR MCAL - PORT Driver Header
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * STM32F429 Discovery Board PORT Driver Header based on AUTOSAR principles
 * Reference: AUTOSAR SWS Port Driver R22-11
 */
#ifndef PORT_H
#define PORT_H

/* AUTOSAR Port Driver Configuration Parameters */
#ifndef PORT_DEV_ERROR_DETECT
#define PORT_DEV_ERROR_DETECT           STD_ON  /* Enable/Disable development error detection */
#endif

#ifndef PORT_SET_PIN_DIRECTION_API
#define PORT_SET_PIN_DIRECTION_API      STD_ON  /* Enable/Disable Port_SetPinDirection API */
#endif

#ifndef PORT_SET_PIN_MODE_API  
#define PORT_SET_PIN_MODE_API           STD_ON  /* Enable/Disable Port_SetPinMode API */
#endif

#ifndef PORT_VERSION_INFO_API
#define PORT_VERSION_INFO_API           STD_ON  /* Enable/Disable Port_GetVersionInfo API */
#endif

/* ================================ [ INCLUDES  ] ============================================== */
#include "Std_Types.h"

#if (PORT_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ================================ [ MACROS    ] ============================================== */
/* Module ID for PORT */
#define MODULE_ID_PORT                  102U

/* AUTOSAR Port Driver Version Information */
#define PORT_VENDOR_ID                  1U      /* STM32F4 Implementation Vendor ID */
#define PORT_MODULE_ID                  102U    /* AUTOSAR Module ID for Port */
#define PORT_AR_RELEASE_MAJOR_VERSION   4U      /* AUTOSAR Release Major Version */
#define PORT_AR_RELEASE_MINOR_VERSION   4U      /* AUTOSAR Release Minor Version */
#define PORT_AR_RELEASE_REVISION_VERSION 0U     /* AUTOSAR Release Revision Version */
#define PORT_SW_MAJOR_VERSION           1U      /* Software Major Version */
#define PORT_SW_MINOR_VERSION           0U      /* Software Minor Version */
#define PORT_SW_PATCH_VERSION           0U      /* Software Patch Version */

/* PORT API Service IDs */
#define PORT_SID_INIT                   0x00U   /* Port_Init() */
#define PORT_SID_SET_PIN_DIRECTION      0x01U   /* Port_SetPinDirection() */
#define PORT_SID_REFRESH_PORT_DIRECTION 0x02U   /* Port_RefreshPortDirection() */
#define PORT_SID_GET_VERSION_INFO       0x03U   /* Port_GetVersionInfo() */
#define PORT_SID_SET_PIN_MODE           0x04U   /* Port_SetPinMode() */

/* PORT Error Codes - AUTOSAR SWS_Port_00051 */
#define PORT_E_PARAM_PIN                0x0AU   /* Invalid Pin ID */
#define PORT_E_DIRECTION_UNCHANGEABLE   0x0BU   /* Pin direction cannot be changed */
#define PORT_E_INIT_FAILED              0x0CU   /* Port initialization failed */
#define PORT_E_PARAM_INVALID_MODE       0x0DU   /* Invalid Pin Mode */
#define PORT_E_MODE_UNCHANGEABLE        0x0EU   /* Pin mode cannot be changed */
#define PORT_E_UNINIT                   0x0FU   /* Port not initialized */
#define PORT_E_PARAM_POINTER            0x10U   /* NULL pointer parameter */

/* Port IDs for STM32F4 */
typedef enum {
    PORT_A = 0,
    PORT_B = 1,
    PORT_C = 2,
    PORT_D = 3,
    PORT_E = 4,
    PORT_F = 5,
    PORT_G = 6,
    PORT_H_ID = 7,
    PORT_I_ID = 8
} Port_PortIdType;

/* Pin IDs (0-15 for each port) */
typedef uint8_t Port_PinIdType;

/* Pin ID creation macro */
#define PORT_PIN_ID(port, pin)          ((uint16_t)(((uint16_t)(port) << 8) | (uint16_t)(pin)))

/* Pin ID extraction macros */
#define PORT_GET_PORT_ID(pinId)         ((Port_PortIdType)((pinId) >> 8))
#define PORT_GET_PIN_ID(pinId)          ((Port_PinIdType)((pinId) & 0xFF))

/* Pin Directions */
#define PORT_PIN_IN                     0U
#define PORT_PIN_OUT                    1U

/* Pin Modes */
#define PORT_PIN_MODE_DIO               0U
#define PORT_PIN_MODE_CAN               1U
#define PORT_PIN_MODE_UART              2U
#define PORT_PIN_MODE_SPI               3U
#define PORT_PIN_MODE_I2C               4U
#define PORT_PIN_MODE_PWM               5U
#define PORT_PIN_MODE_ADC               6U

/* Pin Pull Types */
#define PORT_PIN_PULL_NONE              0U
#define PORT_PIN_PULL_UP                1U
#define PORT_PIN_PULL_DOWN              2U

/* Pin Speed Types */
#define PORT_PIN_SPEED_LOW              0U
#define PORT_PIN_SPEED_MEDIUM           1U
#define PORT_PIN_SPEED_HIGH             2U
#define PORT_PIN_SPEED_VERY_HIGH        3U

/* Pin Levels */
#define PORT_PIN_LEVEL_LOW              0U
#define PORT_PIN_LEVEL_HIGH             1U

/* ================================ [ TYPES     ] ============================================== */
/* AUTOSAR SWS_Port_00013 - Port Status */
typedef enum {
    PORT_UNINIT = 0,
    PORT_INIT
} Port_StatusType;

/* AUTOSAR SWS_Port_00229 - Port Pin Type */
typedef uint16_t Port_PinType;

/* AUTOSAR SWS_Port_00230 - Port Pin Direction Type */
typedef uint8_t Port_PinDirectionType;

/* AUTOSAR SWS_Port_00231 - Port Pin Mode Type */
typedef uint8_t Port_PinModeType;

/* Additional types for STM32F4 implementation */
typedef uint8_t Port_PinPullType;
typedef uint8_t Port_PinSpeedType;
typedef uint8_t Port_PinLevelType;

/* AUTOSAR SWS_Port_00013 - Port Pin Configuration Structure */
typedef struct {
    Port_PinType pinId;                     /* Pin ID (port + pin) */
    Port_PinModeType pinMode;               /* Pin mode (DIO, CAN, UART, etc.) */
    Port_PinDirectionType pinDirection;     /* Pin direction (IN/OUT) */
    Port_PinPullType pinPull;              /* Pin pull-up/down configuration */
    Port_PinSpeedType pinSpeed;            /* Pin speed */
    Port_PinLevelType pinLevel;            /* Initial pin level for output pins */
    boolean isDirectionChangeable;          /* Can direction be changed at runtime */
    boolean isModeChangeable;              /* Can mode be changed at runtime */
} Port_PinConfigType;

/* AUTOSAR SWS_Port_00013 - Port Configuration Structure */
typedef struct {
    const Port_PinConfigType *portPinConfigs;
    uint16_t numOfPortPins;
} Port_ConfigType;

/* ================================ [ DECLARES  ] ============================================== */
extern const Port_ConfigType Port_Config;

/* ================================ [ DATAS     ] ============================================== */

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Initialize PORT driver
 * @param ConfigPtr Pointer to PORT configuration
 * @requirement SWS_Port_00140 - Port_Init shall initialize the whole Port structure
 * @requirement SWS_Port_00041 - During initialization the Port Driver shall
 *              initialize all configured pins with the configuration set
 * @requirement SWS_Port_00055 - If development error detection is enabled,
 *              the Port Driver shall check that the parameter ConfigPtr is not NULL pointer
 */
void Port_Init(const Port_ConfigType *ConfigPtr);

/**
 * @brief Set pin direction
 * @param Pin Pin ID
 * @param Direction Pin direction
 * @requirement SWS_Port_00141 - The function Port_SetPinDirection shall set the port pin direction
 * @requirement SWS_Port_00063 - The function Port_SetPinDirection shall only be available to the user
 *              if the pre-compile parameter PortSetPinDirectionApi is set to TRUE
 * @requirement SWS_Port_00086 - The function Port_SetPinDirection shall only set the direction
 *              of the pin to input or output if the direction is changeable
 */
void Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction);

/**
 * @brief Refresh port direction
 * @requirement SWS_Port_00142 - The function Port_RefreshPortDirection shall refresh the direction
 *              of all configured ports to the configured direction
 * @requirement SWS_Port_00061 - The function Port_RefreshPortDirection shall exclude those port pins
 *              from refreshing that are configured as pin direction changeable during runtime
 */
void Port_RefreshPortDirection(void);

/**
 * @brief Set pin mode
 * @param Pin Pin ID
 * @param Mode Pin mode
 * @requirement SWS_Port_00145 - The function Port_SetPinMode shall set the port pin mode
 * @requirement SWS_Port_00125 - The function Port_SetPinMode shall only be available to the user
 *              if the pre-compile parameter PortSetPinModeApi is set to TRUE
 * @requirement SWS_Port_00128 - The function Port_SetPinMode shall only set the mode
 *              of the pin if the mode is changeable during runtime
 */
void Port_SetPinMode(Port_PinType Pin, Port_PinModeType Mode);

/**
 * @brief Get version information
 * @param versioninfo Pointer to where to store the version information
 * @requirement SWS_Port_00143 - The function Port_GetVersionInfo shall return the version
 *              information of this module
 * @requirement SWS_Port_00225 - If development error detection for the Port module is enabled,
 *              the function Port_GetVersionInfo shall check the parameter versioninfo for
 *              being a null pointer and raise the development error PORT_E_PARAM_POINTER
 */
#if (PORT_VERSION_INFO_API == STD_ON)
void Port_GetVersionInfo(Std_VersionInfoType *versioninfo);
#endif

#ifdef __cplusplus
}
#endif

#endif /* PORT_H */
