/**
 * STM32F4 AUTOSAR MCAL - Hardware Abstraction Layer
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Minimal hardware abstraction for MCAL drivers
 * This replaces STM32 HAL for AUTOSAR MCAL implementation
 */
#ifndef STM32F4_HAL_H
#define STM32F4_HAL_H

/* ================================ [ INCLUDES  ] ============================================== */
#include "stm32f4xx.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ================================ [ MACROS    ] ============================================== */
/* HAL Status definitions */
typedef enum {
    HAL_OK       = 0x00U,
    HAL_ERROR    = 0x01U,
    HAL_BUSY     = 0x02U,
    HAL_TIMEOUT  = 0x03U
} HAL_StatusTypeDef;

/* GPIO States */
typedef enum {
    GPIO_PIN_RESET = 0U,
    GPIO_PIN_SET
} GPIO_PinState;

/* Use CMSIS definitions for ENABLE/DISABLE/FunctionalState */

/* HAL Tick Priority */
#define TICK_INT_PRIORITY               0x0FU     /*!< tick interrupt priority (lowest by default) */
#define HAL_MAX_DELAY                   0xFFFFFFFFU

/* ================================ [ GPIO DEFINITIONS ] ======================================= */
/* GPIO Modes */
#define GPIO_MODE_INPUT                 0x00000000U   /*!< Input Floating Mode */
#define GPIO_MODE_OUTPUT_PP             0x00000001U   /*!< Output Push Pull Mode */
#define GPIO_MODE_OUTPUT_OD             0x00000011U   /*!< Output Open Drain Mode */
#define GPIO_MODE_AF_PP                 0x00000002U   /*!< Alternate Function Push Pull Mode */
#define GPIO_MODE_AF_OD                 0x00000012U   /*!< Alternate Function Open Drain Mode */
#define GPIO_MODE_ANALOG                0x00000003U   /*!< Analog Mode */
#define GPIO_MODE_IT_RISING             0x10110000U   /*!< External Interrupt Mode with Rising edge trigger detection */
#define GPIO_MODE_IT_FALLING            0x10210000U   /*!< External Interrupt Mode with Falling edge trigger detection */
#define GPIO_MODE_IT_RISING_FALLING     0x10310000U   /*!< External Interrupt Mode with Rising/Falling edge trigger detection */

/* GPIO Pull */
#define GPIO_NOPULL                     0x00000000U   /*!< No Pull-up or Pull-down activation */
#define GPIO_PULLUP                     0x00000001U   /*!< Pull-up activation */
#define GPIO_PULLDOWN                   0x00000002U   /*!< Pull-down activation */

/* GPIO Speed */
#define GPIO_SPEED_FREQ_LOW             0x00000000U   /*!< IO works at 2 MHz, please refer to the product datasheet */
#define GPIO_SPEED_FREQ_MEDIUM          0x00000001U   /*!< range 12,5 MHz to 50 MHz, please refer to the product datasheet */
#define GPIO_SPEED_FREQ_HIGH            0x00000002U   /*!< range 25 MHz to 100 MHz, please refer to the product datasheet */
#define GPIO_SPEED_FREQ_VERY_HIGH       0x00000003U   /*!< range 50 MHz to 200 MHz, please refer to the product datasheet */

/* GPIO Alternate Functions for STM32F429 */
#define GPIO_AF7_USART1                 0x07U   /*!< USART1 Alternate Function mapping */
#define GPIO_AF9_CAN1                   0x09U   /*!< CAN1 Alternate Function mapping */
#define GPIO_AF0_MCO                    0x00  /* MCO (MCO1 and MCO2) Alternate Function mapping

/* GPIO Pin definitions */
#define GPIO_PIN_0                      ((uint16_t)0x0001)  /* Pin 0 selected */
#define GPIO_PIN_1                      ((uint16_t)0x0002)  /* Pin 1 selected */
#define GPIO_PIN_2                      ((uint16_t)0x0004)  /* Pin 2 selected */
#define GPIO_PIN_3                      ((uint16_t)0x0008)  /* Pin 3 selected */
#define GPIO_PIN_4                      ((uint16_t)0x0010)  /* Pin 4 selected */
#define GPIO_PIN_5                      ((uint16_t)0x0020)  /* Pin 5 selected */
#define GPIO_PIN_6                      ((uint16_t)0x0040)  /* Pin 6 selected */
#define GPIO_PIN_7                      ((uint16_t)0x0080)  /* Pin 7 selected */
#define GPIO_PIN_8                      ((uint16_t)0x0100)  /* Pin 8 selected */
#define GPIO_PIN_9                      ((uint16_t)0x0200)  /* Pin 9 selected */
#define GPIO_PIN_10                     ((uint16_t)0x0400)  /* Pin 10 selected */
#define GPIO_PIN_11                     ((uint16_t)0x0800)  /* Pin 11 selected */
#define GPIO_PIN_12                     ((uint16_t)0x1000)  /* Pin 12 selected */
#define GPIO_PIN_13                     ((uint16_t)0x2000)  /* Pin 13 selected */
#define GPIO_PIN_14                     ((uint16_t)0x4000)  /* Pin 14 selected */
#define GPIO_PIN_15                     ((uint16_t)0x8000)  /* Pin 15 selected */

/* ================================ [ CAN DEFINITIONS ] ======================================== */
/* CAN Operating modes */
#define CAN_MODE_NORMAL                 0x00000000U                           /*!< Normal mode */
#define CAN_MODE_LOOPBACK               CAN_BTR_LBKM                         /*!< Loopback mode */
#define CAN_MODE_SILENT                 CAN_BTR_SILM                         /*!< Silent mode */
#define CAN_MODE_SILENT_LOOPBACK        (CAN_BTR_LBKM | CAN_BTR_SILM)       /*!< Loopback combined with silent mode */

/* CAN Synchronization jump width */
#define CAN_SJW_1TQ                     0x00000000U             /*!< 1 time quantum */
#define CAN_SJW_2TQ                     CAN_BTR_SJW_0           /*!< 2 time quantum */
#define CAN_SJW_3TQ                     CAN_BTR_SJW_1           /*!< 3 time quantum */
#define CAN_SJW_4TQ                     CAN_BTR_SJW             /*!< 4 time quantum */

/* CAN Time segment 1 */
#define CAN_BS1_1TQ                     0x00000000U                                         /*!< 1 time quantum */
#define CAN_BS1_2TQ                     CAN_BTR_TS1_0                                      /*!< 2 time quantum */
#define CAN_BS1_3TQ                     CAN_BTR_TS1_1                                      /*!< 3 time quantum */
#define CAN_BS1_4TQ                     (CAN_BTR_TS1_1 | CAN_BTR_TS1_0)                   /*!< 4 time quantum */
#define CAN_BS1_5TQ                     CAN_BTR_TS1_2                                      /*!< 5 time quantum */
#define CAN_BS1_6TQ                     (CAN_BTR_TS1_2 | CAN_BTR_TS1_0)                   /*!< 6 time quantum */
#define CAN_BS1_7TQ                     (CAN_BTR_TS1_2 | CAN_BTR_TS1_1)                   /*!< 7 time quantum */
#define CAN_BS1_8TQ                     (CAN_BTR_TS1_2 | CAN_BTR_TS1_1 | CAN_BTR_TS1_0)  /*!< 8 time quantum */
#define CAN_BS1_9TQ                     CAN_BTR_TS1_3                                      /*!< 9 time quantum */
#define CAN_BS1_10TQ                    (CAN_BTR_TS1_3 | CAN_BTR_TS1_0)                   /*!< 10 time quantum */
#define CAN_BS1_11TQ                    (CAN_BTR_TS1_3 | CAN_BTR_TS1_1)                   /*!< 11 time quantum */
#define CAN_BS1_12TQ                    (CAN_BTR_TS1_3 | CAN_BTR_TS1_1 | CAN_BTR_TS1_0)  /*!< 12 time quantum */
#define CAN_BS1_13TQ                    (CAN_BTR_TS1_3 | CAN_BTR_TS1_2)                   /*!< 13 time quantum */
#define CAN_BS1_14TQ                    (CAN_BTR_TS1_3 | CAN_BTR_TS1_2 | CAN_BTR_TS1_0)  /*!< 14 time quantum */
#define CAN_BS1_15TQ                    (CAN_BTR_TS1_3 | CAN_BTR_TS1_2 | CAN_BTR_TS1_1)  /*!< 15 time quantum */
#define CAN_BS1_16TQ                    CAN_BTR_TS1                                        /*!< 16 time quantum */

/* CAN Time segment 2 */
#define CAN_BS2_1TQ                     0x00000000U                             /*!< 1 time quantum */
#define CAN_BS2_2TQ                     CAN_BTR_TS2_0                          /*!< 2 time quantum */
#define CAN_BS2_3TQ                     CAN_BTR_TS2_1                          /*!< 3 time quantum */
#define CAN_BS2_4TQ                     (CAN_BTR_TS2_1 | CAN_BTR_TS2_0)       /*!< 4 time quantum */
#define CAN_BS2_5TQ                     CAN_BTR_TS2_2                          /*!< 5 time quantum */
#define CAN_BS2_6TQ                     (CAN_BTR_TS2_2 | CAN_BTR_TS2_0)       /*!< 6 time quantum */
#define CAN_BS2_7TQ                     (CAN_BTR_TS2_2 | CAN_BTR_TS2_1)       /*!< 7 time quantum */
#define CAN_BS2_8TQ                     CAN_BTR_TS2                            /*!< 8 time quantum */

/* CAN Filter modes */
#define CAN_FILTERMODE_IDMASK           0x00000000U                           /*!< Identifier mask mode */
#define CAN_FILTERMODE_IDLIST           CAN_FM1R_FBM0                        /*!< Identifier list mode */

/* CAN Filter scales */
#define CAN_FILTERSCALE_16BIT           0x00000000U                           /*!< Two 16-bit filters */
#define CAN_FILTERSCALE_32BIT           CAN_FS1R_FSC0                        /*!< One 32-bit filter */

/* CAN Identifier types */
#define CAN_ID_STD                      0x00000000U                           /*!< Standard Id */
#define CAN_ID_EXT                      CAN_RI0R_IDE                         /*!< Extended Id */

/* CAN Remote transmission requests */
#define CAN_RTR_DATA                    0x00000000U                           /*!< Data frame */
#define CAN_RTR_REMOTE                  CAN_RI0R_RTR                         /*!< Remote frame */

/* CAN Receive FIFOs */
#define CAN_RX_FIFO0                    0x00000000U                           /*!< CAN receive FIFO 0 */
#define CAN_RX_FIFO1                    CAN_F0R1_FB0                         /*!< CAN receive FIFO 1 */

/* CAN Flags */
#define CAN_FLAG_BOF                    CAN_ESR_BOFF                         /*!< Bus-off flag */
#define CAN_FLAG_WKU                    CAN_MSR_WKUI                         /*!< Wake-up flag */

/* CAN Macros */
#define __HAL_CAN_GET_FLAG(__HANDLE__, __FLAG__) \
    (((__FLAG__) == CAN_FLAG_BOF) ? ((__HANDLE__)->Instance->ESR & (__FLAG__)) : \
     ((__HANDLE__)->Instance->MSR & (__FLAG__)))

#define __HAL_CAN_CLEAR_FLAG(__HANDLE__, __FLAG__) \
    do { \
        if ((__FLAG__) == CAN_FLAG_WKU) { \
            (__HANDLE__)->Instance->MSR = CAN_MSR_WKUI; \
        } \
    } while(0)

/* ================================ [ RCC DEFINITIONS ] ======================================== */
/* RCC PLL configuration */
#define RCC_PLLP_DIV2                   0x00000000U
#define RCC_PLLP_DIV4                   RCC_PLLCFGR_PLLP_0
#define RCC_PLLP_DIV6                   RCC_PLLCFGR_PLLP_1
#define RCC_PLLP_DIV8                   RCC_PLLCFGR_PLLP

#define RCC_PLLSOURCE_HSI               RCC_PLLCFGR_PLLSRC_HSI
#define RCC_PLLSOURCE_HSE               RCC_PLLCFGR_PLLSRC_HSE

/* RCC System clock source */
#define RCC_SYSCLKSOURCE_HSI            RCC_CFGR_SW_HSI
#define RCC_SYSCLKSOURCE_HSE            RCC_CFGR_SW_HSE
#define RCC_SYSCLKSOURCE_PLLCLK         RCC_CFGR_SW_PLL

/* RCC AHB Clock divider */
#define RCC_SYSCLK_DIV1                 RCC_CFGR_HPRE_DIV1
#define RCC_SYSCLK_DIV2                 RCC_CFGR_HPRE_DIV2
#define RCC_SYSCLK_DIV4                 RCC_CFGR_HPRE_DIV4
#define RCC_SYSCLK_DIV8                 RCC_CFGR_HPRE_DIV8
#define RCC_SYSCLK_DIV16                RCC_CFGR_HPRE_DIV16

/* RCC APB Clock divider */
#define RCC_HCLK_DIV1                   RCC_CFGR_PPRE1_DIV1
#define RCC_HCLK_DIV2                   RCC_CFGR_PPRE1_DIV2
#define RCC_HCLK_DIV4                   RCC_CFGR_PPRE1_DIV4
#define RCC_HCLK_DIV8                   RCC_CFGR_PPRE1_DIV8
#define RCC_HCLK_DIV16                  RCC_CFGR_PPRE1_DIV16

/* RCC Oscillator types */
#define RCC_OSCILLATORTYPE_NONE         0x00000000U
#define RCC_OSCILLATORTYPE_HSE          0x00000001U
#define RCC_OSCILLATORTYPE_HSI          0x00000002U
#define RCC_OSCILLATORTYPE_LSE          0x00000004U
#define RCC_OSCILLATORTYPE_LSI          0x00000008U

/* RCC HSE state */
#define RCC_HSE_OFF                     0x00000000U
#define RCC_HSE_ON                      RCC_CR_HSEON
#define RCC_HSE_BYPASS                  (RCC_CR_HSEBYP | RCC_CR_HSEON)

/* RCC HSI state */
#define RCC_HSI_OFF                     0x00000000U
#define RCC_HSI_ON                      RCC_CR_HSION

/* RCC PLL state */
#define RCC_PLL_NONE                    0x00000000U
#define RCC_PLL_OFF                     0x00000001U
#define RCC_PLL_ON                      0x00000002U

/* RCC Clock types */
#define RCC_CLOCKTYPE_SYSCLK             0x00000001U
#define RCC_CLOCKTYPE_HCLK               0x00000002U
#define RCC_CLOCKTYPE_PCLK1              0x00000004U
#define RCC_CLOCKTYPE_PCLK2              0x00000008U

/* RCC System clock source */
#define RCC_SYSCLKSOURCE_HSI            RCC_CFGR_SW_HSI
#define RCC_SYSCLKSOURCE_HSE            RCC_CFGR_SW_HSE
#define RCC_SYSCLKSOURCE_PLLCLK         RCC_CFGR_SW_PLL

/* Flash Latency */
#define FLASH_LATENCY_0                 FLASH_ACR_LATENCY_0WS   /*!< FLASH Zero Latency cycle */
#define FLASH_LATENCY_1                 FLASH_ACR_LATENCY_1WS   /*!< FLASH One Latency cycle */
#define FLASH_LATENCY_2                 FLASH_ACR_LATENCY_2WS   /*!< FLASH Two Latency cycles */
#define FLASH_LATENCY_3                 FLASH_ACR_LATENCY_3WS   /*!< FLASH Three Latency cycles */
#define FLASH_LATENCY_4                 FLASH_ACR_LATENCY_4WS   /*!< FLASH Four Latency cycles */
#define FLASH_LATENCY_5                 FLASH_ACR_LATENCY_5WS   /*!< FLASH Five Latency cycles */

/* PWR Regulator voltage scaling */
#define PWR_REGULATOR_VOLTAGE_SCALE1    PWR_CR_VOS             /*!< Scale 1 mode(default value at reset): the maximum value of fHCLK = 168 MHz. */
#define PWR_REGULATOR_VOLTAGE_SCALE2    PWR_CR_VOS_1           /*!< Scale 2 mode: the maximum value of fHCLK = 144 MHz. */
#define PWR_REGULATOR_VOLTAGE_SCALE3    PWR_CR_VOS_0           /*!< Scale 3 mode: the maximum value of fHCLK = 120 MHz. */

/* HSI calibration default value */
#define RCC_HSICALIBRATION_DEFAULT      0x10U

/* Helper macro for unused variables */
#define UNUSED(x) ((void)(x))

/* ================================ [ TYPES     ] ============================================== */
/* PLL Configuration */
typedef struct {
    uint32_t PLLState;      /*!< PLL state */
    uint32_t PLLSource;     /*!< PLL entry clock source */
    uint32_t PLLM;          /*!< Division factor for PLL VCO input clock */
    uint32_t PLLN;          /*!< Multiplication factor for PLL VCO output clock */
    uint32_t PLLP;          /*!< Division factor for main system clock (SYSCLK) */
    uint32_t PLLQ;          /*!< Division factor for OTG FS, SDIO and RNG clocks */
} RCC_PLLInitTypeDef;

/* RCC Oscillator Configuration */
typedef struct {
    uint32_t OscillatorType;       /*!< The oscillators to be configured */
    uint32_t HSEState;             /*!< The new state of the HSE */
    uint32_t HSIState;             /*!< The new state of the HSI */
    uint32_t HSICalibrationValue;  /*!< The HSI calibration trimming value */
    RCC_PLLInitTypeDef PLL;        /*!< PLL structure parameters */
} RCC_OscInitTypeDef;

/* RCC System Clock Configuration */
typedef struct {
    uint32_t ClockType;             /*!< The clock to be configured */
    uint32_t SYSCLKSource;          /*!< The clock source (SYSCLK) */
    uint32_t AHBCLKDivider;         /*!< The AHB clock (HCLK) divider */
    uint32_t APB1CLKDivider;        /*!< The APB1 clock (PCLK1) divider */
    uint32_t APB2CLKDivider;        /*!< The APB2 clock (PCLK2) divider */
} RCC_ClkInitTypeDef;

/* GPIO Configuration */
typedef struct {
    uint32_t Pin;       /*!< Specifies the GPIO pins to be configured */
    uint32_t Mode;      /*!< Specifies the operating mode for the selected pins */
    uint32_t Pull;      /*!< Specifies the Pull-up or Pull-Down activation for the selected pins */
    uint32_t Speed;     /*!< Specifies the speed for the selected pins */
    uint32_t Alternate; /*!< Peripheral to be connected to the selected pins */
} GPIO_InitTypeDef;

/* CAN Configuration */
typedef struct {
    uint32_t Prescaler;                /*!< Specifies the length of a time quantum */
    uint32_t Mode;                     /*!< Specifies the CAN operating mode */
    uint32_t SyncJumpWidth;            /*!< Specifies the maximum number of time quanta */
    uint32_t TimeSeg1;                 /*!< Specifies the number of time quanta in Bit Segment 1 */
    uint32_t TimeSeg2;                 /*!< Specifies the number of time quanta in Bit Segment 2 */
    uint32_t TimeTriggeredMode;        /*!< Enable or disable the time triggered communication mode */
    uint32_t AutoBusOff;               /*!< Enable or disable the automatic bus-off management */
    uint32_t AutoWakeUp;               /*!< Enable or disable the automatic wake-up mode */
    uint32_t AutoRetransmission;       /*!< Enable or disable the non-automatic retransmission mode */
    uint32_t ReceiveFifoLocked;        /*!< Enable or disable the Receive FIFO Locked mode */
    uint32_t TransmitFifoPriority;     /*!< Enable or disable the transmit FIFO priority */
} CAN_InitTypeDef;

/* CAN handle Structure definition */
typedef struct {
    CAN_TypeDef                 *Instance;  /*!< Register base address */
    CAN_InitTypeDef             Init;       /*!< CAN required parameters */
    uint32_t                    State;      /*!< CAN communication state */
    uint32_t                    ErrorCode;  /*!< CAN Error code */
} CAN_HandleTypeDef;

/* CAN Tx message header structure definition */
typedef struct {
    uint32_t StdId;                  /*!< Specifies the standard identifier */
    uint32_t ExtId;                  /*!< Specifies the extended identifier */
    uint32_t IDE;                    /*!< Specifies the type of identifier for the message that will be transmitted */
    uint32_t RTR;                    /*!< Specifies the type of frame for the message that will be transmitted */
    uint32_t DLC;                    /*!< Specifies the length of the frame that will be transmitted */
    uint32_t TransmitGlobalTime;     /*!< Specifies whether the timestamp counter value captured on start of frame transmission */
} CAN_TxHeaderTypeDef;

/* CAN Rx message header structure definition */
typedef struct {
    uint32_t StdId;                  /*!< Specifies the standard identifier */
    uint32_t ExtId;                  /*!< Specifies the extended identifier */
    uint32_t IDE;                    /*!< Specifies the type of identifier for the message that will be received */
    uint32_t RTR;                    /*!< Specifies the type of frame for the received message */
    uint32_t DLC;                    /*!< Specifies the length of the frame that will be received */
    uint32_t Timestamp;              /*!< Specifies the timestamp counter value captured on start of frame reception */
    uint32_t FilterMatchIndex;       /*!< Specifies the index of matching acceptance filter element */
} CAN_RxHeaderTypeDef;

/* CAN filter configuration structure definition */
typedef struct {
    uint32_t FilterIdHigh;          /*!< Specifies the filter identification number (MSBs for a 32-bit configuration) */
    uint32_t FilterIdLow;           /*!< Specifies the filter identification number (LSBs for a 32-bit configuration) */
    uint32_t FilterMaskIdHigh;      /*!< Specifies the filter mask number or identification number */
    uint32_t FilterMaskIdLow;       /*!< Specifies the filter mask number or identification number */
    uint32_t FilterFIFOAssignment;  /*!< Specifies the FIFO (0 or 1U) which will be assigned to the filter */
    uint32_t FilterBank;            /*!< Specifies the filter bank which will be initialized */
    uint32_t FilterMode;            /*!< Specifies the filter mode to be initialized */
    uint32_t FilterScale;           /*!< Specifies the filter scale */
    uint32_t FilterActivation;      /*!< Enable or disable the filter */
    uint32_t SlaveStartFilterBank;  /*!< Select the start filter bank for the slave CAN instance */
} CAN_FilterTypeDef;

/* ================================ [ FUNCTIONS ] ============================================== */
/* Basic HAL functions that MCAL needs */
HAL_StatusTypeDef HAL_Init(void);
void HAL_Delay(uint32_t Delay);
uint32_t HAL_GetTick(void);
void HAL_IncTick(void);

/* RCC functions */
HAL_StatusTypeDef HAL_RCC_OscConfig(RCC_OscInitTypeDef *RCC_OscInitStruct);
HAL_StatusTypeDef HAL_RCC_ClockConfig(RCC_ClkInitTypeDef *RCC_ClkInitStruct, uint32_t FLatency);

/* GPIO functions */
void HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef *GPIO_Init);
GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
void HAL_GPIO_WritePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState);
void HAL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);

/* CAN functions */
HAL_StatusTypeDef HAL_CAN_Init(CAN_HandleTypeDef *hcan);
HAL_StatusTypeDef HAL_CAN_DeInit(CAN_HandleTypeDef *hcan);
HAL_StatusTypeDef HAL_CAN_Start(CAN_HandleTypeDef *hcan);
HAL_StatusTypeDef HAL_CAN_Stop(CAN_HandleTypeDef *hcan);
HAL_StatusTypeDef HAL_CAN_RequestSleep(CAN_HandleTypeDef *hcan);
HAL_StatusTypeDef HAL_CAN_AddTxMessage(CAN_HandleTypeDef *hcan, CAN_TxHeaderTypeDef *pHeader, uint8_t aData[], uint32_t *pTxMailbox);
HAL_StatusTypeDef HAL_CAN_GetRxMessage(CAN_HandleTypeDef *hcan, uint32_t RxFifo, CAN_RxHeaderTypeDef *pHeader, uint8_t aData[]);
uint32_t HAL_CAN_GetRxFifoFillLevel(CAN_HandleTypeDef *hcan, uint32_t RxFifo);
uint32_t HAL_CAN_GetTxMailboxesFreeLevel(CAN_HandleTypeDef *hcan);
HAL_StatusTypeDef HAL_CAN_ConfigFilter(CAN_HandleTypeDef *hcan, CAN_FilterTypeDef *sFilterConfig);
HAL_StatusTypeDef HAL_CAN_ResetError(CAN_HandleTypeDef *hcan);

/* Clock enable macros */
#define __HAL_RCC_GPIOA_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg = 0x00U; \
                                        SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOAEN);\
                                        /* Delay after an RCC peripheral clock enabling */ \
                                        tmpreg = READ_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOAEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_GPIOB_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg = 0x00U; \
                                        SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOBEN);\
                                        tmpreg = READ_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOBEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_GPIOC_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg = 0x00U; \
                                        SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOCEN);\
                                        tmpreg = READ_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOCEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_GPIOD_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg = 0x00U; \
                                        SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIODEN);\
                                        tmpreg = READ_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIODEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_GPIOE_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg = 0x00U; \
                                        SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOEEN);\
                                        tmpreg = READ_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOEEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_GPIOF_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg = 0x00U; \
                                        SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOFEN);\
                                        tmpreg = READ_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOFEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_GPIOG_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg = 0x00U; \
                                        SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOGEN);\
                                        tmpreg = READ_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOGEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_GPIOH_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg = 0x00U; \
                                        SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOHEN);\
                                        tmpreg = READ_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOHEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_GPIOI_CLK_ENABLE()   do { \
                                        __IO uint32_t tmpreg = 0x00U; \
                                        SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOIEN);\
                                        tmpreg = READ_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOIEN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_CAN1_CLK_ENABLE()    do { \
                                        __IO uint32_t tmpreg = 0x00U; \
                                        SET_BIT(RCC->APB1ENR, RCC_APB1ENR_CAN1EN);\
                                        tmpreg = READ_BIT(RCC->APB1ENR, RCC_APB1ENR_CAN1EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_USART1_CLK_ENABLE()  do { \
                                        __IO uint32_t tmpreg = 0x00U; \
                                        SET_BIT(RCC->APB2ENR, RCC_APB2ENR_USART1EN);\
                                        tmpreg = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_USART1EN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_RCC_PWR_CLK_ENABLE()     do { \
                                        __IO uint32_t tmpreg = 0x00U; \
                                        SET_BIT(RCC->APB1ENR, RCC_APB1ENR_PWREN);\
                                        tmpreg = READ_BIT(RCC->APB1ENR, RCC_APB1ENR_PWREN);\
                                        UNUSED(tmpreg); \
                                      } while(0U)

#define __HAL_PWR_VOLTAGESCALING_CONFIG(__REGULATOR__) do { \
                                                        __IO uint32_t tmpreg = 0x00U; \
                                                        MODIFY_REG(PWR->CR, PWR_CR_VOS, (__REGULATOR__)); \
                                                        tmpreg = READ_BIT(PWR->CR, PWR_CR_VOS); \
                                                        UNUSED(tmpreg); \
                                                      } while(0U)

/* ================================ [ FUNCTION DECLARATIONS ] ================================== */

/* HAL Core Functions */
HAL_StatusTypeDef HAL_Init(void);
HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority);
void HAL_IncTick(void);
uint32_t HAL_GetTick(void);
void HAL_Delay(uint32_t Delay);

/* System Clock Functions */
void SystemCoreClockUpdate(void);

/* GPIO Functions */
void HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef *GPIO_Init);
void HAL_GPIO_WritePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState);
GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);

#ifdef __cplusplus
}
#endif

#endif /* STM32F4_HAL_H */
