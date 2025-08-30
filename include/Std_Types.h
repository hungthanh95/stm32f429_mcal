/**
 * STM32F4 AUTOSAR MCAL - Standard Types
 * Copyright (C) 2025 STM32F4 Implementation
 *
 * AUTOSAR standard types for STM32F4 implementation
 */
#ifndef STD_TYPES_H
#define STD_TYPES_H

/* ================================ [ INCLUDES  ] ============================================== */
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ================================ [ MACROS    ] ============================================== */
#ifndef TRUE
#define TRUE    1U
#endif

#ifndef FALSE
#define FALSE   0U
#endif

#ifndef NULL
#define NULL    ((void*)0)
#endif

/* Standard return values */
#define E_OK        0x00U
#define E_NOT_OK    0x01U

/* Standard levels */
#define STD_LOW     0x00U
#define STD_HIGH    0x01U

#define STD_IDLE    0x00U
#define STD_ACTIVE  0x01U

#define STD_OFF     0x00U
#define STD_ON      0x01U

/* ================================ [ TYPES     ] ============================================== */
typedef uint8_t Std_ReturnType;
typedef uint8_t boolean;

/* AUTOSAR SWS_Std_00015 - Version information structure */
typedef struct {
    uint16_t vendorID;           /* Vendor ID */
    uint16_t moduleID;           /* Module ID */
    uint8_t  sw_major_version;   /* Software major version */
    uint8_t  sw_minor_version;   /* Software minor version */
    uint8_t  sw_patch_version;   /* Software patch version */
} Std_VersionInfoType;

/* ================================ [ FUNCTIONS ] ============================================== */

#ifdef __cplusplus
}
#endif

#endif /* STD_TYPES_H */
