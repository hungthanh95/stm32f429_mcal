/**
 * STM32F4 AUTOSAR MCAL - SysTick Debug Test
 * Copyright (C) 2025 STM32F4 Implementation
 * 
 * Simple test to debug SysTick functionality
 */

/* ================================ [ INCLUDES  ] ============================================== */
#include "stm32f4_hal.h"
#include <stdio.h>
#include <stdint.h>

/* ================================ [ MACROS    ] ============================================== */
#define TICK_INT_PRIORITY 0x0FU

/* ================================ [ TYPES     ] ============================================== */

/* ================================ [ DECLARES  ] ============================================== */
extern volatile uint32_t uwTick; /* Access internal uwTick variable */

/* ================================ [ DATAS     ] ============================================== */

/* ================================ [ LOCALS    ] ============================================== */

/* ================================ [ FUNCTIONS ] ============================================== */

/**
 * Main function for SysTick debug test
 */
int main(void)
{
    printf("=== SysTick Debug Test ===\n");
    
    /* Initialize HAL */
    printf("1. Initializing HAL...\n");
    if (HAL_Init() != HAL_OK) {
        printf("ERROR: HAL_Init failed!\n");
        return -1;
    }
    printf("   HAL_Init: OK\n");
    
    /* Initialize SysTick */
    printf("2. Initializing SysTick...\n");
    if (HAL_InitTick(TICK_INT_PRIORITY) != HAL_OK) {
        printf("ERROR: HAL_InitTick failed!\n");
        return -1;
    }
    printf("   HAL_InitTick: OK\n");
    
    /* Check initial tick value */
    uint32_t initial_tick = HAL_GetTick();
    printf("3. Initial tick value: %lu\n", initial_tick);
    
    /* Wait and check if tick is incrementing */
    printf("4. Testing tick increment over 5 seconds...\n");
    for (int i = 0; i < 5; i++) {
        uint32_t tick_before = HAL_GetTick();
        printf("   Second %d: tick_before=%lu", i+1, tick_before);
        
        /* Busy wait for approximately 1 second (rough estimate) */
        for (volatile uint32_t j = 0; j < 1600000; j++) {
            /* Busy wait loop */
        }
        
        uint32_t tick_after = HAL_GetTick();
        printf(", tick_after=%lu, difference=%lu\n", tick_after, tick_after - tick_before);
        
        if (tick_after == tick_before) {
            printf("   WARNING: Tick not incrementing!\n");
        }
    }
    
    /* Test HAL_Delay function */
    printf("5. Testing HAL_Delay function...\n");
    uint32_t delay_start = HAL_GetTick();
    printf("   Before HAL_Delay(1000): tick=%lu\n", delay_start);
    
    HAL_Delay(1000); /* Should delay for 1 second */
    
    uint32_t delay_end = HAL_GetTick();
    printf("   After HAL_Delay(1000): tick=%lu, elapsed=%lu\n", delay_end, delay_end - delay_start);
    
    if ((delay_end - delay_start) >= 1000 && (delay_end - delay_start) <= 1100) {
        printf("   HAL_Delay: WORKING CORRECTLY\n");
    } else {
        printf("   HAL_Delay: NOT WORKING (expected ~1000ms, got %lums)\n", delay_end - delay_start);
    }
    
    /* Direct check of uwTick variable */
    printf("6. Direct uwTick check...\n");
    uint32_t direct_tick1 = uwTick;
    for (volatile uint32_t k = 0; k < 800000; k++) { /* Small delay */ }
    uint32_t direct_tick2 = uwTick;
    printf("   uwTick before: %lu, after: %lu, difference: %lu\n", 
           direct_tick1, direct_tick2, direct_tick2 - direct_tick1);
    
    printf("=== SysTick Debug Test Complete ===\n");
    
    /* Infinite loop */
    while (1) {
        /* Do nothing */
    }
    
    return 0;
}
