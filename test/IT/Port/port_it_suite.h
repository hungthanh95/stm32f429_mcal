/**
 * STM32F4 AUTOSAR MCAL - PORT Driver Integration Test Suite Header
 * Copyright (C) 2025 STM32F4 Implementation
 * 
 * Integration Test Suite definitions for PORT Driver
 */

#ifndef PORT_IT_SUITE_H
#define PORT_IT_SUITE_H

/* ================================ [ INCLUDES  ] ============================================== */
#include "port_it_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ================================ [ MACROS    ] ============================================== */

/* Test Suite Version */
#define IT_PORT_SUITE_VERSION_MAJOR     1
#define IT_PORT_SUITE_VERSION_MINOR     0
#define IT_PORT_SUITE_VERSION_PATCH     0

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */

/* Main test execution functions */
extern IT_Port_TestResult_t IT_Port_RunAllTests(void);
extern IT_Port_TestResult_t IT_Port_RunCategoryTests(uint8_t category);

/* Test configuration access */
extern const Port_ConfigType IT_Port_BasicTestConfig;
extern const Port_ConfigType IT_Port_AdvancedTestConfig;
extern const Port_ConfigType IT_Port_CommunicationTestConfig;

#ifdef __cplusplus
}
#endif

#endif /* PORT_IT_SUITE_H */
