/**
 * STM32F4 AUTOSAR MCAL - Default Error Tracer (Det) Header
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * Development Error Tracer based on AUTOSAR principles
 * Reference: AUTOSAR SWS Det R22-11
 */
#ifndef DET_H
#define DET_H

/* ================================ [ INCLUDES  ] ============================================== */
#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ================================ [ MACROS    ] ============================================== */
/* Det Module ID */
#define MODULE_ID_DET                   15U

/* Det Instance ID */
#define DET_INSTANCE_ID                 0U

/* Det API Service IDs */
#define DET_SID_REPORT_ERROR            0x01U
#define DET_SID_START                   0x02U
#define DET_SID_INIT                    0x00U
#define DET_SID_GET_VERSION_INFO        0x03U

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */

/* ================================ [ DATAS     ] ============================================== */

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * @brief Report development error
 * @param ModuleId Module ID where error occurred
 * @param InstanceId Instance ID where error occurred
 * @param ApiId API service ID where error occurred
 * @param ErrorId Error ID to be reported
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType Det_ReportError(uint16_t ModuleId, uint8_t InstanceId, uint8_t ApiId, uint8_t ErrorId);

/**
 * @brief Initialize Det module
 */
void Det_Init(void);

/**
 * @brief Start Det module
 */
void Det_Start(void);

/**
 * @brief Get version information
 * @param versioninfo Pointer to store version information
 */
#ifdef DET_VERSION_INFO_API
#if (DET_VERSION_INFO_API == STD_ON)
void Det_GetVersionInfo(Std_VersionInfoType *versioninfo);
#endif
#endif

#ifdef __cplusplus
}
#endif

#endif /* DET_H */
