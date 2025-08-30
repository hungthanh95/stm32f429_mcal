/**
 * STM32F4 AUTOSAR MCAL - PORT Driver Integration Test Utilities Header
 * Copyright (C) 2025 STM32F4 Implementation
 * 
 * Utility functions and definitions for PORT Driver Integration Tests
 */

#ifndef PORT_IT_UTILS_H
#define PORT_IT_UTILS_H

/* ================================ [ INCLUDES  ] ============================================== */
#include "port_it_config.h"
#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ================================ [ MACROS    ] ============================================== */

/* Test assertion macros */
#define IT_ASSERT(condition, message) \
    do { \
        IT_Port_Utils_StartTest(__func__); \
        if (condition) { \
            IT_Port_Utils_TestPass(__func__, message); \
        } else { \
            IT_Port_Utils_TestFail(__func__, message); \
            return; \
        } \
    } while(0)

#define IT_ASSERT_RETURN(condition, message, retval) \
    do { \
        if (!(condition)) { \
            IT_Port_Utils_TestFail(__func__, message); \
            return retval; \
        } \
    } while(0)

#define IT_PASS(message) \
    do { \
        IT_Port_Utils_TestPass(__func__, message); \
    } while(0)

#define IT_FAIL(message) \
    do { \
        IT_Port_Utils_TestFail(__func__, message); \
    } while(0)

#define IT_SKIP(reason) \
    do { \
        IT_Port_Utils_TestSkip(__func__, reason); \
        return; \
    } while(0)

/* Timing macros */
#define IT_DELAY_MS(ms) IT_Port_Utils_DelayWithTimeout(ms)
#define IT_DELAY_US(us) \
    do { \
        for (volatile uint32_t i = 0; i < (us * (SystemCoreClock / 1000000U) / 3U); i++) { \
            __NOP(); \
        } \
    } while(0)

/* Pin operation macros */
#define IT_READ_PIN(pin, state) IT_Port_Utils_ReadPin(pin, state)
#define IT_WRITE_PIN(pin, state) IT_Port_Utils_WritePin(pin, state)
#define IT_TOGGLE_PIN(pin) IT_Port_Utils_TogglePin(pin)

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */

/* Test management functions */
extern void IT_Port_Utils_Init(void);
extern void IT_Port_Utils_StartTest(const char* testName);
extern void IT_Port_Utils_TestPass(const char* testName, const char* message);
extern void IT_Port_Utils_TestFail(const char* testName, const char* message);
extern void IT_Port_Utils_TestSkip(const char* testName, const char* reason);
extern boolean IT_Port_Utils_ShouldSkipTest(uint8_t testCategory);

/* Result management functions */
extern IT_Port_TestResult_t IT_Port_Utils_GetResults(void);
extern void IT_Port_Utils_PrintSummary(void);
extern void IT_Port_Utils_Reset(void);

/* Configuration functions */
extern void IT_Port_Utils_SetConfig(const IT_Port_TestConfig_t* config);
extern IT_Port_TestConfig_t IT_Port_Utils_GetConfig(void);

/* Timing utilities */
extern boolean IT_Port_Utils_DelayWithTimeout(uint32_t delayMs);

/* Pin manipulation utilities */
extern boolean IT_Port_Utils_ReadPin(Port_PinType pin, boolean* state);
extern boolean IT_Port_Utils_WritePin(Port_PinType pin, boolean state);
extern boolean IT_Port_Utils_TogglePin(Port_PinType pin);
extern boolean IT_Port_Utils_BlinkPin(Port_PinType pin, uint32_t count, uint32_t onTimeMs, uint32_t offTimeMs);

/* Hardware verification utilities */
extern boolean IT_Port_Utils_WaitForButtonPress(Port_PinType buttonPin, uint32_t timeoutMs);
extern boolean IT_Port_Utils_VerifyHardware(void);

#ifdef __cplusplus
}
#endif

#endif /* PORT_IT_UTILS_H */
