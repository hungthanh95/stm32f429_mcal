/**
 * STM32F4 AUTOSAR MCAL - CAN Driver Header
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * STM32F429 Discovery Board CAN Driver Header based on AUTOSAR principles
 * Reference: AUTOSAR SWS CAN Driver R20-11
 */
#ifndef CAN_H
#define CAN_H

/* ================================ [ INCLUDES  ] ============================================== */
#include "Std_Types.h"
#include "Port.h"
#include "stm32f4_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ================================ [ MACROS    ] ============================================== */
/* Module ID for CAN */
#define MODULE_ID_CAN                   104U

/* CAN Error Codes */
#define CAN_E_PARAM_POINTER             0x01U
#define CAN_E_PARAM_HANDLE              0x02U
#define CAN_E_PARAM_DATA_LENGTH         0x03U
#define CAN_E_PARAM_CONTROLLER          0x04U
#define CAN_E_UNINIT                    0x05U
#define CAN_E_TRANSITION                0x06U
#define CAN_E_PARAM_BAUDRATE            0x07U
#define CAN_E_INIT_FAILED               0x09U
#define CAN_E_PARAM_LPDU                0x0AU

/* CAN Return Values */
#define CAN_BUSY                        0x02U

/* CAN Controller IDs */
#define CAN_CONTROLLER_0                0U
#define CAN_CONTROLLER_1                1U

/* CAN Hardware Handles */
#define CAN_HTH_0                       0U
#define CAN_HTH_1                       1U
#define CAN_HRH_0                       0U
#define CAN_HRH_1                       1U

/* CAN Message ID Types */
#define CAN_ID_TYPE_STANDARD            0U
#define CAN_ID_TYPE_EXTENDED            1U

/* ================================ [ TYPES     ] ============================================== */
typedef enum {
    CAN_UNINIT = 0,
    CAN_INIT
} Can_StatusType;

typedef enum {
    CAN_CS_UNINIT = 0,
    CAN_CS_STOPPED,
    CAN_CS_STARTED,
    CAN_CS_SLEEP
} Can_ControllerStateType;

typedef uint8_t Can_HwHandleType;
typedef uint16_t Can_IdType;

typedef struct {
    Can_IdType id;          /* CAN message ID */
    uint8_t length;         /* Data length (0-8) */
    uint8_t *sdu;          /* Pointer to data */
} Can_PduType;

typedef struct {
    uint8_t controllerId;           /* Controller ID */
    CAN_TypeDef *canInstance;       /* CAN hardware instance */
    uint32_t baudrate;              /* Baudrate in bps */
    Port_PinType rxPin;             /* RX pin configuration */
    Port_PinType txPin;             /* TX pin configuration */
    Can_ControllerStateType state;  /* Controller state */
    uint32_t rxFifo;               /* RX FIFO assignment */
    uint16_t prescaler;            /* Baudrate prescaler */
    uint32_t timeSeg1;             /* Time segment 1 */
    uint32_t timeSeg2;             /* Time segment 2 */
    uint32_t syncJumpWidth;        /* Sync jump width */
} Can_ControllerConfigType;

typedef struct {
    const Can_ControllerConfigType *controllers;
    uint8_t numOfControllers;
} Can_ConfigType;

/* ================================ [ DECLARES  ] ============================================== */
extern const Can_ConfigType Can_Config;

/* ================================ [ DATAS     ] ============================================== */

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Initialize CAN driver
 * @param Config Pointer to CAN configuration
 */
void Can_Init(const Can_ConfigType *Config);

/**
 * @brief Set CAN controller mode
 * @param Controller Controller ID
 * @param Transition Target state
 * @return E_OK: success, E_NOT_OK: failure
 */
Std_ReturnType Can_SetControllerMode(uint8_t Controller, Can_ControllerStateType Transition);

/**
 * @brief Get CAN controller mode
 * @param Controller Controller ID
 * @param ControllerModePtr Pointer to store controller mode
 * @return E_OK: success, E_NOT_OK: failure
 */
Std_ReturnType Can_GetControllerMode(uint8_t Controller, Can_ControllerStateType *ControllerModePtr);

/**
 * @brief Write CAN message
 * @param Hth Hardware transmit handle
 * @param PduInfo Pointer to PDU information
 * @return E_OK: success, E_NOT_OK: failure, CAN_BUSY: busy
 */
Std_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType *PduInfo);

/**
 * @brief Process CAN reception (main function)
 */
void Can_MainFunction_Read(void);

/**
 * @brief Process CAN transmission (main function)
 */
void Can_MainFunction_Write(void);

/**
 * @brief Process bus-off recovery (main function)
 */
void Can_MainFunction_BusOff(void);

/**
 * @brief Process wakeup detection (main function)
 */
void Can_MainFunction_WakeUp(void);

/**
 * @brief De-initialize CAN driver
 */
void Can_DeInit(void);

#ifdef __cplusplus
}
#endif

#endif /* CAN_H */
