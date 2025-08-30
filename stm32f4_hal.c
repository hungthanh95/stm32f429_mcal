/**
 * STM32F4 AUTOSAR MCAL - Minimal HAL Implementation
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Minimal HAL functions for MCAL drivers
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include <stddef.h>
#include <stdint.h>
#include "stm32f4xx.h"
#include "stm32f4_hal.h"

/* ================================ [ MACROS    ] ============================================== */
static __IO uint32_t uwTick;

/* System Core Clock variable */
uint32_t SystemCoreClock = 16000000U; /* Default HSI clock frequency */

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */

/* ================================ [ DATAS     ] ============================================== */

/* ================================ [ LOCALS    ] ============================================== */

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * Initialize the HAL Library
 */
HAL_StatusTypeDef HAL_Init(void)
{
    /* Configure Flash prefetch, Instruction cache, Data cache */
    FLASH->ACR |= FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN;
    
    /* Set Interrupt Group Priority */
    NVIC_SetPriorityGrouping(0x00000003);
    
    /* Initialize systick */
    uwTick = 0;
    
    return HAL_OK;
}

/**
 * Provide a tick value in millisecond
 */
uint32_t HAL_GetTick(void)
{
    return uwTick;
}

/**
 * This function provides accurate delay (in milliseconds)
 */
void HAL_Delay(uint32_t Delay)
{
    uint32_t tickstart = HAL_GetTick();
    uint32_t wait = Delay;

    /* Add a freq to guarantee minimum wait */
    if (wait < 0xFFFFFFFFU) {
        wait += 1;
    }

    while ((HAL_GetTick() - tickstart) < wait) {
        /* Wait */
    }
}

/**
 * Increment tick
 */
void HAL_IncTick(void)
{
    uwTick++;
}

/**
 * Configure the RCC Oscillators
 */
HAL_StatusTypeDef HAL_RCC_OscConfig(RCC_OscInitTypeDef *RCC_OscInitStruct)
{
    uint32_t tickstart;

    /* Check for HSE configuration */
    if (RCC_OscInitStruct->OscillatorType & RCC_OSCILLATORTYPE_HSE) {
        /* Check HSE State */
        if (RCC_OscInitStruct->HSEState != RCC_HSE_OFF) {
            /* Enable HSE */
            SET_BIT(RCC->CR, RCC_CR_HSEON);

            /* Wait for HSE ready */
            tickstart = HAL_GetTick();
            while (!(RCC->CR & RCC_CR_HSERDY)) {
                if ((HAL_GetTick() - tickstart) > 100) { /* 100ms timeout */
                    return HAL_TIMEOUT;
                }
            }
        } else {
            /* Disable HSE */
            CLEAR_BIT(RCC->CR, RCC_CR_HSEON);

            /* Wait for HSE to be disabled */
            tickstart = HAL_GetTick();
            while (RCC->CR & RCC_CR_HSERDY) {
                if ((HAL_GetTick() - tickstart) > 100) {
                    return HAL_TIMEOUT;
                }
            }
        }
    }

    /* Check for HSI configuration */
    if (RCC_OscInitStruct->OscillatorType & RCC_OSCILLATORTYPE_HSI) {
        /* Check HSI State */
        if (RCC_OscInitStruct->HSIState != RCC_HSI_OFF) {
            /* Enable HSI */
            SET_BIT(RCC->CR, RCC_CR_HSION);

            /* Wait for HSI ready */
            tickstart = HAL_GetTick();
            while (!(RCC->CR & RCC_CR_HSIRDY)) {
                if ((HAL_GetTick() - tickstart) > 100) {
                    return HAL_TIMEOUT;
                }
            }

            /* Adjust HSI calibration */
            MODIFY_REG(RCC->CR, RCC_CR_HSITRIM, 
                      (RCC_OscInitStruct->HSICalibrationValue << RCC_CR_HSITRIM_Pos));
        } else {
            /* Disable HSI */
            CLEAR_BIT(RCC->CR, RCC_CR_HSION);
        }
    }

    /* Configure PLL */
    if (RCC_OscInitStruct->PLL.PLLState != RCC_PLL_NONE) {
        /* Disable PLL */
        CLEAR_BIT(RCC->CR, RCC_CR_PLLON);

        /* Wait for PLL to be disabled */
        tickstart = HAL_GetTick();
        while (RCC->CR & RCC_CR_PLLRDY) {
            if ((HAL_GetTick() - tickstart) > 100) {
                return HAL_TIMEOUT;
            }
        }

        if (RCC_OscInitStruct->PLL.PLLState == RCC_PLL_ON) {
            /* Configure PLL */
            MODIFY_REG(RCC->PLLCFGR,
                      (RCC_PLLCFGR_PLLSRC | RCC_PLLCFGR_PLLM | RCC_PLLCFGR_PLLN | RCC_PLLCFGR_PLLP | RCC_PLLCFGR_PLLQ),
                      (RCC_OscInitStruct->PLL.PLLSource | 
                       (RCC_OscInitStruct->PLL.PLLM) |
                       (RCC_OscInitStruct->PLL.PLLN << RCC_PLLCFGR_PLLN_Pos) |
                       (((RCC_OscInitStruct->PLL.PLLP >> 1) - 1) << RCC_PLLCFGR_PLLP_Pos) |
                       (RCC_OscInitStruct->PLL.PLLQ << RCC_PLLCFGR_PLLQ_Pos)));

            /* Enable PLL */
            SET_BIT(RCC->CR, RCC_CR_PLLON);

            /* Wait for PLL ready */
            tickstart = HAL_GetTick();
            while (!(RCC->CR & RCC_CR_PLLRDY)) {
                if ((HAL_GetTick() - tickstart) > 100) {
                    return HAL_TIMEOUT;
                }
            }
        }
    }

    return HAL_OK;
}

/**
 * Configure the RCC Clocks
 */
HAL_StatusTypeDef HAL_RCC_ClockConfig(RCC_ClkInitTypeDef *RCC_ClkInitStruct, uint32_t FLatency)
{
    uint32_t tickstart;

    /* Configure Flash latency */
    MODIFY_REG(FLASH->ACR, FLASH_ACR_LATENCY, FLatency);

    /* Configure HCLK */
    if (RCC_ClkInitStruct->ClockType & RCC_CLOCKTYPE_HCLK) {
        MODIFY_REG(RCC->CFGR, RCC_CFGR_HPRE, RCC_ClkInitStruct->AHBCLKDivider);
    }

    /* Configure SYSCLK */
    if (RCC_ClkInitStruct->ClockType & RCC_CLOCKTYPE_SYSCLK) {
        MODIFY_REG(RCC->CFGR, RCC_CFGR_SW, RCC_ClkInitStruct->SYSCLKSource);

        /* Wait for system clock to be ready */
        tickstart = HAL_GetTick();
        while ((RCC->CFGR & RCC_CFGR_SWS) != (RCC_ClkInitStruct->SYSCLKSource << RCC_CFGR_SWS_Pos)) {
            if ((HAL_GetTick() - tickstart) > 5000) { /* 5s timeout */
                return HAL_TIMEOUT;
            }
        }
    }

    /* Configure PCLK1 */
    if (RCC_ClkInitStruct->ClockType & RCC_CLOCKTYPE_PCLK1) {
        MODIFY_REG(RCC->CFGR, RCC_CFGR_PPRE1, RCC_ClkInitStruct->APB1CLKDivider);
    }

    /* Configure PCLK2 */
    if (RCC_ClkInitStruct->ClockType & RCC_CLOCKTYPE_PCLK2) {
        MODIFY_REG(RCC->CFGR, RCC_CFGR_PPRE2, RCC_ClkInitStruct->APB2CLKDivider);
    }

    return HAL_OK;
}

/**
 * Initialize GPIO
 */
void HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef *GPIO_Init)
{
    uint32_t position;
    uint32_t ioposition;
    uint32_t iocurrent;
    uint32_t temp;

    /* Configure the port pins */
    for (position = 0; position < 16; position++) {
        /* Get the IO position */
        ioposition = 0x01U << position;
        /* Get the current IO position */
        iocurrent = (uint32_t)(GPIO_Init->Pin) & ioposition;

        if (iocurrent == ioposition) {
            /* Configure IO Direction mode (Input, Output, Alternate or Analog) */
            temp = GPIOx->MODER;
            temp &= ~(GPIO_MODER_MODER0 << (position * 2));
            temp |= ((GPIO_Init->Mode & 0x03) << (position * 2));
            GPIOx->MODER = temp;

            /* In case of Output or Alternate function mode selection */
            if ((GPIO_Init->Mode == GPIO_MODE_OUTPUT_PP) || (GPIO_Init->Mode == GPIO_MODE_AF_PP) ||
                (GPIO_Init->Mode == GPIO_MODE_OUTPUT_OD) || (GPIO_Init->Mode == GPIO_MODE_AF_OD)) {
                /* Configure the IO Speed */
                temp = GPIOx->OSPEEDR;
                temp &= ~(GPIO_OSPEEDR_OSPEED0 << (position * 2));
                temp |= (GPIO_Init->Speed << (position * 2));
                GPIOx->OSPEEDR = temp;

                /* Configure the IO Output Type */
                temp = GPIOx->OTYPER;
                temp &= ~(GPIO_OTYPER_OT_0 << position);
                temp |= (((GPIO_Init->Mode & 0x10) >> 4) << position);
                GPIOx->OTYPER = temp;
            }

            /* Activate the Pull-up or Pull down resistor for the current IO */
            temp = GPIOx->PUPDR;
            temp &= ~(GPIO_PUPDR_PUPD0 << (position * 2));
            temp |= ((GPIO_Init->Pull) << (position * 2));
            GPIOx->PUPDR = temp;

            /* In case of Alternate function mode selection */
            if ((GPIO_Init->Mode == GPIO_MODE_AF_PP) || (GPIO_Init->Mode == GPIO_MODE_AF_OD)) {
                /* Configure Alternate function mapped with the current IO */
                temp = GPIOx->AFR[position >> 3];
                temp &= ~(0xF << ((uint32_t)(position & 0x07) * 4));
                temp |= ((uint32_t)(GPIO_Init->Alternate) << (((uint32_t)position & 0x07) * 4));
                GPIOx->AFR[position >> 3] = temp;
            }
        }
    }
}

/**
 * Read the specified input port pin
 */
GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    GPIO_PinState bitstatus;

    if ((GPIOx->IDR & GPIO_Pin) != (uint32_t)GPIO_PIN_RESET) {
        bitstatus = GPIO_PIN_SET;
    } else {
        bitstatus = GPIO_PIN_RESET;
    }
    return bitstatus;
}

/**
 * Set or clear the selected data port bit
 */
void HAL_GPIO_WritePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState)
{
    if (PinState != GPIO_PIN_RESET) {
        GPIOx->BSRR = GPIO_Pin;
    } else {
        GPIOx->BSRR = (uint32_t)GPIO_Pin << 16;
    }
}

/**
 * Toggle the specified GPIO pin
 */
void HAL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    uint32_t odr;

    odr = GPIOx->ODR;
    GPIOx->BSRR = ((odr & GPIO_Pin) << 16) | (~odr & GPIO_Pin);
}

/* ================================ [ CAN FUNCTIONS ] ========================================= */

/**
 * Initialize CAN peripheral
 */
HAL_StatusTypeDef HAL_CAN_Init(CAN_HandleTypeDef *hcan)
{
    uint32_t tickstart;

    /* Check CAN handle */
    if (hcan == NULL) {
        return HAL_ERROR;
    }

    /* Request initialization */
    SET_BIT(hcan->Instance->MCR, CAN_MCR_INRQ);

    /* Wait for initialization mode */
    tickstart = HAL_GetTick();
    while ((hcan->Instance->MSR & CAN_MSR_INAK) == 0) {
        if ((HAL_GetTick() - tickstart) > 10) {
            return HAL_TIMEOUT;
        }
    }

    /* Set bit timing register */
    MODIFY_REG(hcan->Instance->BTR,
               (CAN_BTR_BRP | CAN_BTR_TS1 | CAN_BTR_TS2 | CAN_BTR_SJW | CAN_BTR_LBKM | CAN_BTR_SILM),
               (hcan->Init.Prescaler - 1) |
               hcan->Init.TimeSeg1 |
               hcan->Init.TimeSeg2 |
               hcan->Init.SyncJumpWidth |
               hcan->Init.Mode);

    /* Set CAN master control register */
    MODIFY_REG(hcan->Instance->MCR,
               (CAN_MCR_TTCM | CAN_MCR_ABOM | CAN_MCR_AWUM | CAN_MCR_NART | CAN_MCR_RFLM | CAN_MCR_TXFP),
               (hcan->Init.TimeTriggeredMode |
                hcan->Init.AutoBusOff |
                hcan->Init.AutoWakeUp |
                hcan->Init.AutoRetransmission |
                hcan->Init.ReceiveFifoLocked |
                hcan->Init.TransmitFifoPriority));

    /* Request leave initialization */
    CLEAR_BIT(hcan->Instance->MCR, CAN_MCR_INRQ);

    /* Wait for the acknowledge */
    tickstart = HAL_GetTick();
    while ((hcan->Instance->MSR & CAN_MSR_INAK) != 0) {
        if ((HAL_GetTick() - tickstart) > 10) {
            return HAL_TIMEOUT;
        }
    }

    /* Initialize the error code */
    hcan->ErrorCode = 0;

    /* Initialize the CAN state */
    hcan->State = 1; /* HAL_CAN_STATE_READY */

    return HAL_OK;
}

/**
 * DeInitialize CAN peripheral
 */
HAL_StatusTypeDef HAL_CAN_DeInit(CAN_HandleTypeDef *hcan)
{
    /* Check CAN handle */
    if (hcan == NULL) {
        return HAL_ERROR;
    }

    /* Stop the CAN module */
    HAL_CAN_Stop(hcan);

    /* Reset the CAN peripheral */
    SET_BIT(hcan->Instance->MCR, CAN_MCR_RESET);

    /* Initialize the error code */
    hcan->ErrorCode = 0;

    /* Initialize the CAN state */
    hcan->State = 0; /* HAL_CAN_STATE_RESET */

    return HAL_OK;
}

/**
 * Start CAN communication
 */
HAL_StatusTypeDef HAL_CAN_Start(CAN_HandleTypeDef *hcan)
{
    uint32_t tickstart;

    /* Check CAN handle */
    if (hcan == NULL) {
        return HAL_ERROR;
    }

    /* Request leave initialization */
    CLEAR_BIT(hcan->Instance->MCR, CAN_MCR_INRQ);

    /* Wait for the acknowledge */
    tickstart = HAL_GetTick();
    while ((hcan->Instance->MSR & CAN_MSR_INAK) != 0) {
        if ((HAL_GetTick() - tickstart) > 10) {
            return HAL_TIMEOUT;
        }
    }

    /* Exit from sleep mode */
    CLEAR_BIT(hcan->Instance->MCR, CAN_MCR_SLEEP);

    /* Wait for sleep mode to exit */
    tickstart = HAL_GetTick();
    while ((hcan->Instance->MSR & CAN_MSR_SLAK) != 0) {
        if ((HAL_GetTick() - tickstart) > 10) {
            return HAL_TIMEOUT;
        }
    }

    /* Update state */
    hcan->State = 2; /* HAL_CAN_STATE_LISTENING */

    return HAL_OK;
}

/**
 * Stop CAN communication
 */
HAL_StatusTypeDef HAL_CAN_Stop(CAN_HandleTypeDef *hcan)
{
    uint32_t tickstart;

    /* Check CAN handle */
    if (hcan == NULL) {
        return HAL_ERROR;
    }

    /* Request initialization */
    SET_BIT(hcan->Instance->MCR, CAN_MCR_INRQ);

    /* Wait for initialization mode */
    tickstart = HAL_GetTick();
    while ((hcan->Instance->MSR & CAN_MSR_INAK) == 0) {
        if ((HAL_GetTick() - tickstart) > 10) {
            return HAL_TIMEOUT;
        }
    }

    /* Update state */
    hcan->State = 1; /* HAL_CAN_STATE_READY */

    return HAL_OK;
}

/**
 * Request CAN sleep mode
 */
HAL_StatusTypeDef HAL_CAN_RequestSleep(CAN_HandleTypeDef *hcan)
{
    /* Check CAN handle */
    if (hcan == NULL) {
        return HAL_ERROR;
    }

    /* Request sleep mode */
    SET_BIT(hcan->Instance->MCR, CAN_MCR_SLEEP);

    /* Update state */
    hcan->State = 3; /* HAL_CAN_STATE_SLEEP_PENDING */

    return HAL_OK;
}

/**
 * Add message to Tx FIFO
 */
HAL_StatusTypeDef HAL_CAN_AddTxMessage(CAN_HandleTypeDef *hcan, CAN_TxHeaderTypeDef *pHeader, uint8_t aData[], uint32_t *pTxMailbox)
{
    uint32_t transmitmailbox;

    /* Check for available mailbox */
    if ((hcan->Instance->TSR & CAN_TSR_TME0) != 0) {
        transmitmailbox = 0;
    } else if ((hcan->Instance->TSR & CAN_TSR_TME1) != 0) {
        transmitmailbox = 1;
    } else if ((hcan->Instance->TSR & CAN_TSR_TME2) != 0) {
        transmitmailbox = 2;
    } else {
        return HAL_BUSY;
    }

    /* Store the Tx mailbox */
    *pTxMailbox = transmitmailbox;

    /* Set up the Id */
    if (pHeader->IDE == CAN_ID_STD) {
        hcan->Instance->sTxMailBox[transmitmailbox].TIR = ((pHeader->StdId << CAN_TI0R_STID_Pos) | pHeader->RTR);
    } else {
        hcan->Instance->sTxMailBox[transmitmailbox].TIR = ((pHeader->ExtId << CAN_TI0R_EXID_Pos) | pHeader->IDE | pHeader->RTR);
    }

    /* Set up the DLC */
    hcan->Instance->sTxMailBox[transmitmailbox].TDTR = (pHeader->DLC & 0x0F);

    /* Set up the data field */
    WRITE_REG(hcan->Instance->sTxMailBox[transmitmailbox].TDLR,
              ((uint32_t)aData[3] << CAN_TDL0R_DATA3_Pos) |
              ((uint32_t)aData[2] << CAN_TDL0R_DATA2_Pos) |
              ((uint32_t)aData[1] << CAN_TDL0R_DATA1_Pos) |
              ((uint32_t)aData[0] << CAN_TDL0R_DATA0_Pos));
    WRITE_REG(hcan->Instance->sTxMailBox[transmitmailbox].TDHR,
              ((uint32_t)aData[7] << CAN_TDH0R_DATA7_Pos) |
              ((uint32_t)aData[6] << CAN_TDH0R_DATA6_Pos) |
              ((uint32_t)aData[5] << CAN_TDH0R_DATA5_Pos) |
              ((uint32_t)aData[4] << CAN_TDH0R_DATA4_Pos));

    /* Request transmission */
    SET_BIT(hcan->Instance->sTxMailBox[transmitmailbox].TIR, CAN_TI0R_TXRQ);

    return HAL_OK;
}

/**
 * Get Rx message from FIFO
 */
HAL_StatusTypeDef HAL_CAN_GetRxMessage(CAN_HandleTypeDef *hcan, uint32_t RxFifo, CAN_RxHeaderTypeDef *pHeader, uint8_t aData[])
{
    /* Check that the Rx FIFO is not empty */
    if ((RxFifo == CAN_RX_FIFO0) && ((hcan->Instance->RF0R & CAN_RF0R_FMP0) == 0)) {
        return HAL_ERROR;
    } else if ((RxFifo == CAN_RX_FIFO1) && ((hcan->Instance->RF1R & CAN_RF1R_FMP1) == 0)) {
        return HAL_ERROR;
    }

    /* Get the header */
    if (RxFifo == CAN_RX_FIFO0) {
        /* Get the Id */
        if ((hcan->Instance->sFIFOMailBox[RxFifo].RIR & CAN_RI0R_IDE) == 0) {
            pHeader->IDE = CAN_ID_STD;
            pHeader->StdId = (hcan->Instance->sFIFOMailBox[RxFifo].RIR & CAN_RI0R_STID) >> CAN_RI0R_STID_Pos;
        } else {
            pHeader->IDE = CAN_ID_EXT;
            pHeader->ExtId = (hcan->Instance->sFIFOMailBox[RxFifo].RIR & CAN_RI0R_EXID) >> CAN_RI0R_EXID_Pos;
        }

        pHeader->RTR = (hcan->Instance->sFIFOMailBox[RxFifo].RIR & CAN_RI0R_RTR);
        pHeader->DLC = (hcan->Instance->sFIFOMailBox[RxFifo].RDTR & CAN_RDT0R_DLC);
        pHeader->FilterMatchIndex = (hcan->Instance->sFIFOMailBox[RxFifo].RDTR & CAN_RDT0R_FMI) >> CAN_RDT0R_FMI_Pos;
        pHeader->Timestamp = (hcan->Instance->sFIFOMailBox[RxFifo].RDTR & CAN_RDT0R_TIME) >> CAN_RDT0R_TIME_Pos;

        /* Get the data */
        aData[0] = (uint8_t)((hcan->Instance->sFIFOMailBox[RxFifo].RDLR & CAN_RDL0R_DATA0) >> CAN_RDL0R_DATA0_Pos);
        aData[1] = (uint8_t)((hcan->Instance->sFIFOMailBox[RxFifo].RDLR & CAN_RDL0R_DATA1) >> CAN_RDL0R_DATA1_Pos);
        aData[2] = (uint8_t)((hcan->Instance->sFIFOMailBox[RxFifo].RDLR & CAN_RDL0R_DATA2) >> CAN_RDL0R_DATA2_Pos);
        aData[3] = (uint8_t)((hcan->Instance->sFIFOMailBox[RxFifo].RDLR & CAN_RDL0R_DATA3) >> CAN_RDL0R_DATA3_Pos);
        aData[4] = (uint8_t)((hcan->Instance->sFIFOMailBox[RxFifo].RDHR & CAN_RDH0R_DATA4) >> CAN_RDH0R_DATA4_Pos);
        aData[5] = (uint8_t)((hcan->Instance->sFIFOMailBox[RxFifo].RDHR & CAN_RDH0R_DATA5) >> CAN_RDH0R_DATA5_Pos);
        aData[6] = (uint8_t)((hcan->Instance->sFIFOMailBox[RxFifo].RDHR & CAN_RDH0R_DATA6) >> CAN_RDH0R_DATA6_Pos);
        aData[7] = (uint8_t)((hcan->Instance->sFIFOMailBox[RxFifo].RDHR & CAN_RDH0R_DATA7) >> CAN_RDH0R_DATA7_Pos);

        /* Release the FIFO */
        SET_BIT(hcan->Instance->RF0R, CAN_RF0R_RFOM0);
    }

    return HAL_OK;
}

/**
 * Get Rx FIFO fill level
 */
uint32_t HAL_CAN_GetRxFifoFillLevel(CAN_HandleTypeDef *hcan, uint32_t RxFifo)
{
    if (RxFifo == CAN_RX_FIFO0) {
        return (hcan->Instance->RF0R & CAN_RF0R_FMP0);
    } else {
        return (hcan->Instance->RF1R & CAN_RF1R_FMP1);
    }
}

/**
 * Get Tx mailboxes free level
 */
uint32_t HAL_CAN_GetTxMailboxesFreeLevel(CAN_HandleTypeDef *hcan)
{
    uint32_t freelevel = 0;

    if ((hcan->Instance->TSR & CAN_TSR_TME0) != 0) {
        freelevel++;
    }
    if ((hcan->Instance->TSR & CAN_TSR_TME1) != 0) {
        freelevel++;
    }
    if ((hcan->Instance->TSR & CAN_TSR_TME2) != 0) {
        freelevel++;
    }

    return freelevel;
}

/**
 * Configure CAN filter
 */
HAL_StatusTypeDef HAL_CAN_ConfigFilter(CAN_HandleTypeDef *hcan, CAN_FilterTypeDef *sFilterConfig)
{
    uint32_t filternbrbitpos;

    /* Prevent unused argument compilation warning */
    UNUSED(hcan);

    /* Calculate filter number bit position */
    filternbrbitpos = 1U << (sFilterConfig->FilterBank & 0x1FU);

    /* Filter Deactivation */
    CLEAR_BIT(CAN1->FA1R, filternbrbitpos);

    /* Filter Scale */
    if (sFilterConfig->FilterScale == CAN_FILTERSCALE_16BIT) {
        CLEAR_BIT(CAN1->FS1R, filternbrbitpos);

        /* 16-bit scale for the filter */
        CAN1->sFilterRegister[sFilterConfig->FilterBank].FR1 =
            ((0x0000FFFFU & (uint32_t)sFilterConfig->FilterMaskIdLow) << 16U) |
            (0x0000FFFFU & (uint32_t)sFilterConfig->FilterIdLow);

        CAN1->sFilterRegister[sFilterConfig->FilterBank].FR2 =
            ((0x0000FFFFU & (uint32_t)sFilterConfig->FilterMaskIdHigh) << 16U) |
            (0x0000FFFFU & (uint32_t)sFilterConfig->FilterIdHigh);
    } else {
        SET_BIT(CAN1->FS1R, filternbrbitpos);

        /* 32-bit scale for the filter */
        CAN1->sFilterRegister[sFilterConfig->FilterBank].FR1 =
            ((0x0000FFFFU & (uint32_t)sFilterConfig->FilterIdHigh) << 16U) |
            (0x0000FFFFU & (uint32_t)sFilterConfig->FilterIdLow);

        CAN1->sFilterRegister[sFilterConfig->FilterBank].FR2 =
            ((0x0000FFFFU & (uint32_t)sFilterConfig->FilterMaskIdHigh) << 16U) |
            (0x0000FFFFU & (uint32_t)sFilterConfig->FilterMaskIdLow);
    }

    /* Filter Mode */
    if (sFilterConfig->FilterMode == CAN_FILTERMODE_IDMASK) {
        CLEAR_BIT(CAN1->FM1R, filternbrbitpos);
    } else {
        SET_BIT(CAN1->FM1R, filternbrbitpos);
    }

    /* Filter FIFO assignment */
    if (sFilterConfig->FilterFIFOAssignment == CAN_RX_FIFO0) {
        CLEAR_BIT(CAN1->FFA1R, filternbrbitpos);
    } else {
        SET_BIT(CAN1->FFA1R, filternbrbitpos);
    }

    /* Filter activation */
    if (sFilterConfig->FilterActivation == ENABLE) {
        SET_BIT(CAN1->FA1R, filternbrbitpos);
    }

    return HAL_OK;
}

/**
 * Reset CAN error flags
 */
HAL_StatusTypeDef HAL_CAN_ResetError(CAN_HandleTypeDef *hcan)
{
    /* Reset error code */
    hcan->ErrorCode = 0;

    /* Clear error flags */
    WRITE_REG(hcan->Instance->ESR, 0x00000000U);

    return HAL_OK;
}

/**
 * Initialize HAL tick with specified priority
 */
HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority)
{
    /* Configure SysTick to generate an interrupt every 1ms */
    if (SysTick_Config(SystemCoreClock / 1000U) != 0U) {
        return HAL_ERROR;
    }
    
    /* Configure SysTick interrupt priority */
    if (TickPriority < (1UL << __NVIC_PRIO_BITS)) {
        NVIC_SetPriority(SysTick_IRQn, TickPriority);
        uwTick = 0U;
        return HAL_OK;
    }
    
    return HAL_ERROR;
}

/**
 * Update SystemCoreClock variable
 */
void SystemCoreClockUpdate(void)
{
    /* This is a simplified implementation */
    /* In real implementation, this would calculate the actual system clock */
    /* For now, assume default HSI clock */
    SystemCoreClock = 16000000U; /* 16 MHz HSI */
}

/**
 * System initialization function
 */
void SystemInit(void)
{
    /* FPU settings */
#if (__FPU_PRESENT == 1) && (__FPU_USED == 1)
    SCB->CPACR |= ((3UL << 20)|(3UL << 22));  /* set CP10 and CP11 Full Access */
#endif
    
    /* Reset the RCC clock configuration to the default reset state */
    /* Set HSION bit */
    RCC->CR |= (uint32_t)0x00000001;
    
    /* Reset CFGR register */
    RCC->CFGR = 0x00000000;
    
    /* Reset HSEON, CSSON and PLLON bits */
    RCC->CR &= (uint32_t)0xFEF6FFFF;
    
    /* Reset PLLCFGR register */
    RCC->PLLCFGR = 0x24003010;
    
    /* Reset HSEBYP bit */
    RCC->CR &= (uint32_t)0xFFFBFFFF;
    
    /* Disable all interrupts */
    RCC->CIR = 0x00000000;
}
