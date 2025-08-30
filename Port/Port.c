/**
 * STM32F4 AUTOSAR MCAL - PORT Driver Implementation
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * STM32F429 Discovery Board PORT Driver based on AUTOSAR principles
 * Reference: AUTOSAR SWS Port Driver R22-11
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include "Port.h"

#ifdef UNIT_TEST_BUILD
#include "mock_stm32f4_hal.h"
#else
#include "stm32f4_hal.h"
#endif

#if (PORT_DEV_ERROR_DETECT == STD_ON)
#ifdef UNIT_TEST_BUILD
#include "mock_det.h"
#else
#include "Det.h"
#endif
#endif

/* ================================ [ MACROS    ] ============================================== */

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */
static GPIO_TypeDef* Port_GetGpioBase(Port_PortIdType portId);
static uint32_t Port_GetGpioPin(Port_PinIdType pinId);
static uint32_t Port_ConvertModeToHal(Port_PinModeType pinMode);
static uint32_t Port_ConvertPullToHal(Port_PinPullType pinPull);
static uint32_t Port_ConvertSpeedToHal(Port_PinSpeedType pinSpeed);

/* ================================ [ DATAS     ] ============================================== */
static Port_StatusType portStatus = PORT_UNINIT;

/* STM32F429 Discovery Board Pin Configuration
 * STM32F429 Discovery only has 2 LEDs: LD3 (Red) and LD4 (Green) */
static const Port_PinConfigType portPinConfigs[] = {
    /* LED pins - STM32F429 Discovery actual mapping */
    {
        .pinId = PORT_PIN_ID(PORT_G, 13),        /* LD4 (Green) */
        .pinMode = PORT_PIN_MODE_DIO,
        .pinDirection = PORT_PIN_OUT,
        .pinPull = PORT_PIN_PULL_NONE,
        .pinSpeed = PORT_PIN_SPEED_LOW,
        .pinLevel = PORT_PIN_LEVEL_LOW,
        .isDirectionChangeable = TRUE,
        .isModeChangeable = TRUE
    },
    {
        .pinId = PORT_PIN_ID(PORT_G, 14),        /* LD3 (Red) */
        .pinMode = PORT_PIN_MODE_DIO,
        .pinDirection = PORT_PIN_OUT,
        .pinPull = PORT_PIN_PULL_NONE,
        .pinSpeed = PORT_PIN_SPEED_LOW,
        .pinLevel = PORT_PIN_LEVEL_LOW,
        .isDirectionChangeable = TRUE,
        .isModeChangeable = TRUE
    },
    /* User Button */
    {
        .pinId = PORT_PIN_ID(PORT_A, 0),         /* User Button B1 */
        .pinMode = PORT_PIN_MODE_DIO,
        .pinDirection = PORT_PIN_IN,
        .pinPull = PORT_PIN_PULL_DOWN,
        .pinSpeed = PORT_PIN_SPEED_LOW,
        .pinLevel = PORT_PIN_LEVEL_LOW,
        .isDirectionChangeable = FALSE,
        .isModeChangeable = FALSE
    },
    /* CAN1 pins */
    {
        .pinId = PORT_PIN_ID(PORT_A, 11),        /* CAN1_RX */
        .pinMode = PORT_PIN_MODE_CAN,
        .pinDirection = PORT_PIN_IN,
        .pinPull = PORT_PIN_PULL_UP,
        .pinSpeed = PORT_PIN_SPEED_HIGH,
        .pinLevel = PORT_PIN_LEVEL_HIGH,
        .isDirectionChangeable = FALSE,
        .isModeChangeable = FALSE
    },
    {
        .pinId = PORT_PIN_ID(PORT_A, 12),        /* CAN1_TX */
        .pinMode = PORT_PIN_MODE_CAN,
        .pinDirection = PORT_PIN_OUT,
        .pinPull = PORT_PIN_PULL_UP,
        .pinSpeed = PORT_PIN_SPEED_HIGH,
        .pinLevel = PORT_PIN_LEVEL_HIGH,
        .isDirectionChangeable = FALSE,
        .isModeChangeable = FALSE
    },
    /* UART1 pins for debugging */
    {
        .pinId = PORT_PIN_ID(PORT_A, 9),         /* USART1_TX */
        .pinMode = PORT_PIN_MODE_UART,
        .pinDirection = PORT_PIN_OUT,
        .pinPull = PORT_PIN_PULL_UP,
        .pinSpeed = PORT_PIN_SPEED_HIGH,
        .pinLevel = PORT_PIN_LEVEL_HIGH,
        .isDirectionChangeable = FALSE,
        .isModeChangeable = FALSE
    },
    {
        .pinId = PORT_PIN_ID(PORT_A, 10),        /* USART1_RX */
        .pinMode = PORT_PIN_MODE_UART,
        .pinDirection = PORT_PIN_IN,
        .pinPull = PORT_PIN_PULL_UP,
        .pinSpeed = PORT_PIN_SPEED_HIGH,
        .pinLevel = PORT_PIN_LEVEL_HIGH,
        .isDirectionChangeable = FALSE,
        .isModeChangeable = FALSE
    }
};

const Port_ConfigType Port_Config = {
    .portPinConfigs = portPinConfigs,
    .numOfPortPins = sizeof(portPinConfigs) / sizeof(portPinConfigs[0])
};

/* ================================ [ LOCALS    ] ============================================== */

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
void Port_Init(const Port_ConfigType *ConfigPtr)
{
    uint16_t i;
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    const Port_ConfigType *config;
    
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* SWS_Port_00055: Check for NULL pointer */
    if (ConfigPtr == NULL) {
        Det_ReportError(MODULE_ID_PORT, 0, PORT_SID_INIT, PORT_E_PARAM_POINTER);
        return;
    }
#endif
    
    /* Use provided config */
    config = ConfigPtr;
    
    /* Enable GPIO clocks for all ports */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_GPIOE_CLK_ENABLE();
    __HAL_RCC_GPIOF_CLK_ENABLE();
    __HAL_RCC_GPIOG_CLK_ENABLE();
    __HAL_RCC_GPIOH_CLK_ENABLE();
    __HAL_RCC_GPIOI_CLK_ENABLE();
    
    /* SWS_Port_00041: Initialize all configured pins */
    for (i = 0; i < config->numOfPortPins; i++) {
        const Port_PinConfigType *pinConfig = &config->portPinConfigs[i];
        GPIO_TypeDef *gpioBase = Port_GetGpioBase(PORT_GET_PORT_ID(pinConfig->pinId));
        
        if (gpioBase != NULL) {
            GPIO_InitStruct.Pin = Port_GetGpioPin(PORT_GET_PIN_ID(pinConfig->pinId));
            GPIO_InitStruct.Mode = Port_ConvertModeToHal(pinConfig->pinMode);
            GPIO_InitStruct.Pull = Port_ConvertPullToHal(pinConfig->pinPull);
            GPIO_InitStruct.Speed = Port_ConvertSpeedToHal(pinConfig->pinSpeed);
            
            /* Set alternate function for CAN and UART */
            if (pinConfig->pinMode == PORT_PIN_MODE_CAN) {
                GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;
            } else if (pinConfig->pinMode == PORT_PIN_MODE_UART) {
                GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
            }
            
            HAL_GPIO_Init(gpioBase, &GPIO_InitStruct);
            
            /* Set initial output level for output pins */
            if (pinConfig->pinDirection == PORT_PIN_OUT) {
                HAL_GPIO_WritePin(gpioBase, GPIO_InitStruct.Pin, 
                    (pinConfig->pinLevel == PORT_PIN_LEVEL_HIGH) ? GPIO_PIN_SET : GPIO_PIN_RESET);
            }
        }
    }
    
    /* SWS_Port_00140: Mark driver as initialized */
    portStatus = PORT_INIT;
}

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
void Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction)
{
#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
    uint16_t i;
    
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* SWS_Port_00087: Check if driver is initialized */
    if (portStatus != PORT_INIT) {
        Det_ReportError(MODULE_ID_PORT, 0, PORT_SID_SET_PIN_DIRECTION, PORT_E_UNINIT);
        return;
    }
    
    /* SWS_Port_00087: Check for valid pin ID */
    boolean validPin = FALSE;
    for (i = 0; i < Port_Config.numOfPortPins; i++) {
        if (Port_Config.portPinConfigs[i].pinId == Pin) {
            validPin = TRUE;
            break;
        }
    }
    
    if (!validPin) {
        Det_ReportError(MODULE_ID_PORT, 0, PORT_SID_SET_PIN_DIRECTION, PORT_E_PARAM_PIN);
        return;
    }
#endif
    
    /* Find pin configuration */
    for (i = 0; i < Port_Config.numOfPortPins; i++) {
        if (Port_Config.portPinConfigs[i].pinId == Pin) {
            const Port_PinConfigType *pinConfig = &Port_Config.portPinConfigs[i];
            
            /* SWS_Port_00086: Check if direction is changeable */
            if (pinConfig->isDirectionChangeable) {
                GPIO_TypeDef *gpioBase = Port_GetGpioBase(PORT_GET_PORT_ID(Pin));
                uint32_t gpioPin = Port_GetGpioPin(PORT_GET_PIN_ID(Pin));
                
                GPIO_InitTypeDef GPIO_InitStruct = {0};
                GPIO_InitStruct.Pin = gpioPin;
                GPIO_InitStruct.Mode = (Direction == PORT_PIN_IN) ? GPIO_MODE_INPUT : GPIO_MODE_OUTPUT_PP;
                GPIO_InitStruct.Pull = Port_ConvertPullToHal(pinConfig->pinPull);
                GPIO_InitStruct.Speed = Port_ConvertSpeedToHal(pinConfig->pinSpeed);
                
                HAL_GPIO_Init(gpioBase, &GPIO_InitStruct);
            }
#if (PORT_DEV_ERROR_DETECT == STD_ON)
            else {
                /* SWS_Port_00087: Report error if direction is not changeable */
                Det_ReportError(MODULE_ID_PORT, 0, PORT_SID_SET_PIN_DIRECTION, PORT_E_DIRECTION_UNCHANGEABLE);
            }
#endif
            break;
        }
    }
    
#else
    /* Function not available when PORT_SET_PIN_DIRECTION_API is STD_OFF */
    (void)Pin;      /* Avoid compiler warning */
    (void)Direction; /* Avoid compiler warning */
#endif
}

/**
 * @brief Refresh port direction
 * @requirement SWS_Port_00142 - The function Port_RefreshPortDirection shall refresh the direction
 *              of all configured ports to the configured direction
 * @requirement SWS_Port_00061 - The function Port_RefreshPortDirection shall exclude those port pins
 *              from refreshing that are configured as pin direction changeable during runtime
 */
void Port_RefreshPortDirection(void)
{
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if driver is initialized */
    if (portStatus != PORT_INIT) {
        Det_ReportError(MODULE_ID_PORT, 0, PORT_SID_REFRESH_PORT_DIRECTION, PORT_E_UNINIT);
        return;
    }
#endif
    
    uint16_t i;
    /* SWS_Port_00061: Exclude pins with changeable direction */
    for (i = 0; i < Port_Config.numOfPortPins; i++) {
        const Port_PinConfigType *pinConfig = &Port_Config.portPinConfigs[i];
        
        /* Only refresh pins that are NOT direction changeable */
        if (!pinConfig->isDirectionChangeable) {
            GPIO_TypeDef *gpioBase = Port_GetGpioBase(PORT_GET_PORT_ID(pinConfig->pinId));
            uint32_t gpioPin = Port_GetGpioPin(PORT_GET_PIN_ID(pinConfig->pinId));
            
            GPIO_InitTypeDef GPIO_InitStruct = {0};
            GPIO_InitStruct.Pin = gpioPin;
            GPIO_InitStruct.Mode = Port_ConvertModeToHal(pinConfig->pinMode);
            GPIO_InitStruct.Pull = Port_ConvertPullToHal(pinConfig->pinPull);
            GPIO_InitStruct.Speed = Port_ConvertSpeedToHal(pinConfig->pinSpeed);
            
            if (pinConfig->pinMode == PORT_PIN_MODE_CAN) {
                GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;
            } else if (pinConfig->pinMode == PORT_PIN_MODE_UART) {
                GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
            }
            
            HAL_GPIO_Init(gpioBase, &GPIO_InitStruct);
        }
    }
}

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
void Port_SetPinMode(Port_PinType Pin, Port_PinModeType Mode)
{
#if (PORT_SET_PIN_MODE_API == STD_ON)
    uint16_t i;
    
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if driver is initialized */
    if (portStatus != PORT_INIT) {
        Det_ReportError(MODULE_ID_PORT, 0, PORT_SID_SET_PIN_MODE, PORT_E_UNINIT);
        return;
    }
    
    /* Check for valid pin ID */
    boolean validPin = FALSE;
    for (i = 0; i < Port_Config.numOfPortPins; i++) {
        if (Port_Config.portPinConfigs[i].pinId == Pin) {
            validPin = TRUE;
            break;
        }
    }
    
    if (!validPin) {
        Det_ReportError(MODULE_ID_PORT, 0, PORT_SID_SET_PIN_MODE, PORT_E_PARAM_PIN);
        return;
    }
    
    /* Check for valid mode */
    if (Mode > PORT_PIN_MODE_ADC) {
        Det_ReportError(MODULE_ID_PORT, 0, PORT_SID_SET_PIN_MODE, PORT_E_PARAM_INVALID_MODE);
        return;
    }
#endif
    
    /* Find pin configuration */
    for (i = 0; i < Port_Config.numOfPortPins; i++) {
        if (Port_Config.portPinConfigs[i].pinId == Pin) {
            const Port_PinConfigType *pinConfig = &Port_Config.portPinConfigs[i];
            
            /* SWS_Port_00128: Check if mode is changeable */
            if (pinConfig->isModeChangeable) {
                GPIO_TypeDef *gpioBase = Port_GetGpioBase(PORT_GET_PORT_ID(Pin));
                uint32_t gpioPin = Port_GetGpioPin(PORT_GET_PIN_ID(Pin));
                
                GPIO_InitTypeDef GPIO_InitStruct = {0};
                GPIO_InitStruct.Pin = gpioPin;
                GPIO_InitStruct.Mode = Port_ConvertModeToHal(Mode);
                GPIO_InitStruct.Pull = Port_ConvertPullToHal(pinConfig->pinPull);
                GPIO_InitStruct.Speed = Port_ConvertSpeedToHal(pinConfig->pinSpeed);
                
                if (Mode == PORT_PIN_MODE_CAN) {
                    GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;
                } else if (Mode == PORT_PIN_MODE_UART) {
                    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
                }
                
                HAL_GPIO_Init(gpioBase, &GPIO_InitStruct);
            }
#if (PORT_DEV_ERROR_DETECT == STD_ON)
            else {
                /* Report error if mode is not changeable */
                Det_ReportError(MODULE_ID_PORT, 0, PORT_SID_SET_PIN_MODE, PORT_E_MODE_UNCHANGEABLE);
            }
#endif
            break;
        }
    }
    
#else
    /* Function not available when PORT_SET_PIN_MODE_API is STD_OFF */
    (void)Pin;  /* Avoid compiler warning */
    (void)Mode; /* Avoid compiler warning */
#endif
}

/* ================================ [ LOCALS    ] ============================================== */

/**
 * @brief Get GPIO base address from port ID
 * @param portId Port ID
 * @return GPIO base address
 */
static GPIO_TypeDef* Port_GetGpioBase(Port_PortIdType portId)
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
static uint32_t Port_GetGpioPin(Port_PinIdType pinId)
{
    return (1U << pinId);
}

/**
 * @brief Convert port pin mode to HAL mode
 * @param pinMode Port pin mode
 * @return HAL GPIO mode
 */
static uint32_t Port_ConvertModeToHal(Port_PinModeType pinMode)
{
    switch (pinMode) {
        case PORT_PIN_MODE_DIO:
            return GPIO_MODE_OUTPUT_PP;
        case PORT_PIN_MODE_CAN:
            return GPIO_MODE_AF_PP;
        case PORT_PIN_MODE_UART:
            return GPIO_MODE_AF_PP;
        default:
            return GPIO_MODE_INPUT;
    }
}

/**
 * @brief Convert port pin pull to HAL pull
 * @param pinPull Port pin pull
 * @return HAL GPIO pull
 */
static uint32_t Port_ConvertPullToHal(Port_PinPullType pinPull)
{
    switch (pinPull) {
        case PORT_PIN_PULL_UP:
            return GPIO_PULLUP;
        case PORT_PIN_PULL_DOWN:
            return GPIO_PULLDOWN;
        case PORT_PIN_PULL_NONE:
        default:
            return GPIO_NOPULL;
    }
}

/**
 * @brief Convert port pin speed to HAL speed
 * @param pinSpeed Port pin speed
 * @return HAL GPIO speed
 */
static uint32_t Port_ConvertSpeedToHal(Port_PinSpeedType pinSpeed)
{
    switch (pinSpeed) {
        case PORT_PIN_SPEED_LOW:
            return GPIO_SPEED_FREQ_LOW;
        case PORT_PIN_SPEED_MEDIUM:
            return GPIO_SPEED_FREQ_MEDIUM;
        case PORT_PIN_SPEED_HIGH:
            return GPIO_SPEED_FREQ_HIGH;
        case PORT_PIN_SPEED_VERY_HIGH:
            return GPIO_SPEED_FREQ_VERY_HIGH;
        default:
            return GPIO_SPEED_FREQ_LOW;
    }
}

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
void Port_GetVersionInfo(Std_VersionInfoType *versioninfo)
{
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* SWS_Port_00225: Check for NULL pointer */
    if (versioninfo == NULL) {
        Det_ReportError(MODULE_ID_PORT, 0, PORT_SID_GET_VERSION_INFO, PORT_E_PARAM_POINTER);
        return;
    }
#endif
    
    /* SWS_Port_00143: Fill version information */
    versioninfo->vendorID = PORT_VENDOR_ID;
    versioninfo->moduleID = PORT_MODULE_ID;
    versioninfo->sw_major_version = PORT_SW_MAJOR_VERSION;
    versioninfo->sw_minor_version = PORT_SW_MINOR_VERSION;
    versioninfo->sw_patch_version = PORT_SW_PATCH_VERSION;
}
#endif
