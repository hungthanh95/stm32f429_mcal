/**
 * STM32F4 AUTOSAR MCAL - CAN Driver Implementation
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * STM32F429 Discovery Board CAN Driver based on AUTOSAR principles
 * Reference: AUTOSAR SWS CAN Driver R20-11
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include "Can.h"
#include "Port.h"
#include "stm32f4_hal.h"

/* ================================ [ MACROS    ] ============================================== */
#define CAN_TIMEOUT                     1000U
#define CAN_MAX_DATA_LENGTH            8U

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */
static void Can_ConfigureFilters(void);
static Std_ReturnType Can_ConfigureBaudrate(CAN_HandleTypeDef *hcan, uint32_t baudrate);

/* ================================ [ DATAS     ] ============================================== */
static Can_StatusType canStatus = CAN_UNINIT;

/* CAN Handle */
static CAN_HandleTypeDef hcan1;

/* CAN Controller Configuration */
static Can_ControllerConfigType canControllers[] = {
    {
        .controllerId = CAN_CONTROLLER_0,
        .canInstance = CAN1,
        .baudrate = 500000,                     /* 500 kbps */
        .rxPin = PORT_PIN_ID(PORT_A, 11),       /* CAN1_RX - PA11 */
        .txPin = PORT_PIN_ID(PORT_A, 12),       /* CAN1_TX - PA12 */
        .state = CAN_CS_STOPPED,
        .rxFifo = CAN_RX_FIFO0,
        .prescaler = 5,                         /* Based on 25MHz APB1 clock */
        .timeSeg1 = CAN_BS1_8TQ,               /* 8 time quanta */
        .timeSeg2 = CAN_BS2_1TQ,               /* 1 time quanta */
        .syncJumpWidth = CAN_SJW_1TQ           /* 1 time quantum */
    }
};

const Can_ConfigType Can_Config = {
    .controllers = canControllers,
    .numOfControllers = sizeof(canControllers) / sizeof(canControllers[0])
};

/* ================================ [ LOCALS    ] ============================================== */

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Initialize CAN driver
 * @param Config Pointer to CAN configuration
 */
void Can_Init(const Can_ConfigType *Config)
{
    if (Config == NULL) {
        return;
    }
    
    /* Enable CAN1 clock */
    __HAL_RCC_CAN1_CLK_ENABLE();
    
    /* Enable GPIO clocks for CAN pins (PA11, PA12) */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    /* Initialize CAN1 */
    hcan1.Instance = CAN1;
    hcan1.Init.Prescaler = canControllers[0].prescaler;
    hcan1.Init.Mode = CAN_MODE_NORMAL;
    hcan1.Init.SyncJumpWidth = canControllers[0].syncJumpWidth;
    hcan1.Init.TimeSeg1 = canControllers[0].timeSeg1;
    hcan1.Init.TimeSeg2 = canControllers[0].timeSeg2;
    hcan1.Init.TimeTriggeredMode = DISABLE;
    hcan1.Init.AutoBusOff = ENABLE;
    hcan1.Init.AutoWakeUp = DISABLE;
    hcan1.Init.AutoRetransmission = ENABLE;
    hcan1.Init.ReceiveFifoLocked = DISABLE;
    hcan1.Init.TransmitFifoPriority = DISABLE;
    
    if (HAL_CAN_Init(&hcan1) != HAL_OK) {
        return;
    }
    
    /* Configure CAN filters */
    Can_ConfigureFilters();
    
    canStatus = CAN_INIT;
}

/**
 * @brief Start CAN controller
 * @param Controller Controller ID
 * @return E_OK: success, E_NOT_OK: failure
 */
Std_ReturnType Can_SetControllerMode(uint8_t Controller, Can_ControllerStateType Transition)
{
    if (canStatus != CAN_INIT) {
        return E_NOT_OK;
    }
    
    if (Controller >= Can_Config.numOfControllers) {
        return E_NOT_OK;
    }
    
    Can_ControllerConfigType *ctrlConfig = &canControllers[Controller];
    
    switch (Transition) {
        case CAN_CS_STARTED:
            if (ctrlConfig->state != CAN_CS_STARTED) {
                if (HAL_CAN_Start(&hcan1) != HAL_OK) {
                    return E_NOT_OK;
                }
                ctrlConfig->state = CAN_CS_STARTED;
            }
            break;
            
        case CAN_CS_STOPPED:
            if (ctrlConfig->state != CAN_CS_STOPPED) {
                if (HAL_CAN_Stop(&hcan1) != HAL_OK) {
                    return E_NOT_OK;
                }
                ctrlConfig->state = CAN_CS_STOPPED;
            }
            break;
            
        case CAN_CS_SLEEP:
            if (ctrlConfig->state != CAN_CS_SLEEP) {
                if (HAL_CAN_RequestSleep(&hcan1) != HAL_OK) {
                    return E_NOT_OK;
                }
                ctrlConfig->state = CAN_CS_SLEEP;
            }
            break;
            
        default:
            return E_NOT_OK;
    }
    
    return E_OK;
}

/**
 * @brief Get CAN controller mode
 * @param Controller Controller ID
 * @param ControllerModePtr Pointer to store controller mode
 * @return E_OK: success, E_NOT_OK: failure
 */
Std_ReturnType Can_GetControllerMode(uint8_t Controller, Can_ControllerStateType *ControllerModePtr)
{
    if (canStatus != CAN_INIT) {
        return E_NOT_OK;
    }
    
    if (Controller >= Can_Config.numOfControllers) {
        return E_NOT_OK;
    }
    
    if (ControllerModePtr == NULL) {
        return E_NOT_OK;
    }
    
    *ControllerModePtr = canControllers[Controller].state;
    return E_OK;
}

/**
 * @brief Write CAN message
 * @param Hth Hardware transmit handle
 * @param PduInfo Pointer to PDU information
 * @return E_OK: success, E_NOT_OK: failure, CAN_BUSY: busy
 */
Std_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType *PduInfo)
{
    if (canStatus != CAN_INIT) {
        return E_NOT_OK;
    }
    
    if (PduInfo == NULL) {
        return E_NOT_OK;
    }
    
    if (PduInfo->length > CAN_MAX_DATA_LENGTH) {
        return E_NOT_OK;
    }
    
    if (canControllers[0].state != CAN_CS_STARTED) {
        return E_NOT_OK;
    }
    
    CAN_TxHeaderTypeDef txHeader;
    uint32_t txMailbox;
    
    /* Configure transmission header */
    if (PduInfo->id <= 0x7FF) {
        txHeader.StdId = PduInfo->id;
        txHeader.ExtId = 0;
        txHeader.IDE = CAN_ID_STD;
    } else {
        txHeader.StdId = 0;
        txHeader.ExtId = PduInfo->id;
        txHeader.IDE = CAN_ID_EXT;
    }
    
    txHeader.RTR = CAN_RTR_DATA;
    txHeader.DLC = PduInfo->length;
    txHeader.TransmitGlobalTime = DISABLE;
    
    /* Add message to transmit queue */
    if (HAL_CAN_AddTxMessage(&hcan1, &txHeader, PduInfo->sdu, &txMailbox) != HAL_OK) {
        return CAN_BUSY;
    }
    
    return E_OK;
}

/**
 * @brief Process CAN reception
 * @param Controller Controller ID
 */
void Can_MainFunction_Read(void)
{
    if (canStatus != CAN_INIT) {
        return;
    }
    
    if (canControllers[0].state != CAN_CS_STARTED) {
        return;
    }
    
    CAN_RxHeaderTypeDef rxHeader;
    uint8_t rxData[8];
    
    /* Check for received messages in FIFO0 */
    if (HAL_CAN_GetRxFifoFillLevel(&hcan1, CAN_RX_FIFO0) > 0) {
        if (HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &rxHeader, rxData) == HAL_OK) {
            /* Process received message */
            Can_PduType rxPdu;
            
            if (rxHeader.IDE == CAN_ID_STD) {
                rxPdu.id = rxHeader.StdId;
            } else {
                rxPdu.id = rxHeader.ExtId;
            }
            
            rxPdu.length = rxHeader.DLC;
            rxPdu.sdu = rxData;
            
            /* Call reception notification callback */
            /* CanIf_RxIndication(Hrh, &rxPdu); */
        }
    }
    
    /* Check for received messages in FIFO1 */
    if (HAL_CAN_GetRxFifoFillLevel(&hcan1, CAN_RX_FIFO1) > 0) {
        if (HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO1, &rxHeader, rxData) == HAL_OK) {
            /* Process received message */
            Can_PduType rxPdu;
            
            if (rxHeader.IDE == CAN_ID_STD) {
                rxPdu.id = rxHeader.StdId;
            } else {
                rxPdu.id = rxHeader.ExtId;
            }
            
            rxPdu.length = rxHeader.DLC;
            rxPdu.sdu = rxData;
            
            /* Call reception notification callback */
            /* CanIf_RxIndication(Hrh, &rxPdu); */
        }
    }
}

/**
 * @brief Process CAN transmission
 */
void Can_MainFunction_Write(void)
{
    if (canStatus != CAN_INIT) {
        return;
    }
    
    if (canControllers[0].state != CAN_CS_STARTED) {
        return;
    }
    
    /* Check transmission status and call confirmation callbacks */
    uint32_t txMailboxes = HAL_CAN_GetTxMailboxesFreeLevel(&hcan1);
    
    /* If mailbox becomes free, transmission is complete */
    if (txMailboxes > 0) {
        /* Call transmission confirmation callback */
        /* CanIf_TxConfirmation(PduId); */
    }
}

/**
 * @brief Process bus-off recovery
 */
void Can_MainFunction_BusOff(void)
{
    if (canStatus != CAN_INIT) {
        return;
    }
    
    /* Check for bus-off state and handle recovery */
    if (__HAL_CAN_GET_FLAG(&hcan1, CAN_FLAG_BOF)) {
        /* Bus-off detected - attempt recovery */
        HAL_CAN_ResetError(&hcan1);
        
        /* Notify upper layer */
        /* CanIf_ControllerBusOff(0); */
    }
}

/**
 * @brief Process wakeup detection
 */
void Can_MainFunction_WakeUp(void)
{
    if (canStatus != CAN_INIT) {
        return;
    }
    
    /* Check for wakeup events */
    if (__HAL_CAN_GET_FLAG(&hcan1, CAN_FLAG_WKU)) {
        /* Clear wakeup flag */
        __HAL_CAN_CLEAR_FLAG(&hcan1, CAN_FLAG_WKU);
        
        /* Notify upper layer */
        /* EcuM_CheckWakeup(CAN_WAKEUP_SOURCE); */
    }
}

/**
 * @brief De-initialize CAN driver
 */
void Can_DeInit(void)
{
    if (canStatus == CAN_INIT) {
        HAL_CAN_DeInit(&hcan1);
        canStatus = CAN_UNINIT;
    }
}

/* ================================ [ LOCALS    ] ============================================== */

/**
 * @brief Configure CAN filters
 */
static void Can_ConfigureFilters(void)
{
    CAN_FilterTypeDef canFilter;
    
    /* Configure filter to accept all messages */
    canFilter.FilterBank = 0;
    canFilter.FilterMode = CAN_FILTERMODE_IDMASK;
    canFilter.FilterScale = CAN_FILTERSCALE_32BIT;
    canFilter.FilterIdHigh = 0x0000;
    canFilter.FilterIdLow = 0x0000;
    canFilter.FilterMaskIdHigh = 0x0000;
    canFilter.FilterMaskIdLow = 0x0000;
    canFilter.FilterFIFOAssignment = CAN_RX_FIFO0;
    canFilter.FilterActivation = ENABLE;
    canFilter.SlaveStartFilterBank = 14;
    
    HAL_CAN_ConfigFilter(&hcan1, &canFilter);
}

/**
 * @brief Configure CAN baudrate
 * @param hcan CAN handle
 * @param baudrate Desired baudrate
 * @return E_OK: success, E_NOT_OK: failure
 */
static Std_ReturnType Can_ConfigureBaudrate(CAN_HandleTypeDef *hcan, uint32_t baudrate)
{
    /* Baudrate calculation for 25MHz APB1 clock
     * Baudrate = APB1_Clock / (Prescaler * (TimeSeg1 + TimeSeg2 + 1))
     * For 500 kbps: 25000000 / (5 * (8 + 1 + 1)) = 500000
     */
    
    switch (baudrate) {
        case 1000000:  /* 1 Mbps */
            hcan->Init.Prescaler = 3;
            hcan->Init.TimeSeg1 = CAN_BS1_6TQ;
            hcan->Init.TimeSeg2 = CAN_BS2_1TQ;
            break;
            
        case 500000:   /* 500 kbps */
            hcan->Init.Prescaler = 5;
            hcan->Init.TimeSeg1 = CAN_BS1_8TQ;
            hcan->Init.TimeSeg2 = CAN_BS2_1TQ;
            break;
            
        case 250000:   /* 250 kbps */
            hcan->Init.Prescaler = 10;
            hcan->Init.TimeSeg1 = CAN_BS1_8TQ;
            hcan->Init.TimeSeg2 = CAN_BS2_1TQ;
            break;
            
        case 125000:   /* 125 kbps */
            hcan->Init.Prescaler = 20;
            hcan->Init.TimeSeg1 = CAN_BS1_8TQ;
            hcan->Init.TimeSeg2 = CAN_BS2_1TQ;
            break;
            
        default:
            return E_NOT_OK;
    }
    
    hcan->Init.SyncJumpWidth = CAN_SJW_1TQ;
    
    return E_OK;
}
