/**
 * Test HAL_Init() step by step
 * Add HAL gradually to find where it fails
 */

#include "stm32f4xx.h"
#include "stm32f4_hal.h"
#include <stdint.h>

/* Simple delay */
static void simple_delay(uint32_t count)
{
    volatile uint32_t i;
    for(i = 0; i < count; i++) {
        __NOP();
    }
}

/* LED control functions */
static void led_both_off(void)
{
    GPIOG->BSRR = (1 << (13+16)) | (1 << (14+16)); // Reset bits
}

static void led_green_on(void)
{
    GPIOG->BSRR = (1 << 13) | (1 << (14+16)); // PG13 on, PG14 off
}

static void led_red_on(void)
{
    GPIOG->BSRR = (1 << (13+16)) | (1 << 14); // PG13 off, PG14 on
}

static void led_both_on(void)
{
    GPIOG->BSRR = (1 << 13) | (1 << 14); // Both on
}

static void init_gpio(void)
{
    /* Enable GPIOG clock */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;
    
    /* Configure PG13 and PG14 as output */
    GPIOG->MODER &= ~((3 << (13*2)) | (3 << (14*2)));
    GPIOG->MODER |= ((1 << (13*2)) | (1 << (14*2)));
    GPIOG->OTYPER &= ~((1 << 13) | (1 << 14));
    GPIOG->PUPDR &= ~((3 << (13*2)) | (3 << (14*2)));
    GPIOG->OSPEEDR &= ~((3 << (13*2)) | (3 << (14*2)));
}

int main(void)
{
    /* Step 1: Init GPIO first */
    init_gpio();
    
    /* Signal we started - both LEDs on briefly */
    led_both_on();
    simple_delay(1000000);
    led_both_off();
    simple_delay(500000);
    
    /* Step 2: Try HAL_Init() */
    if (HAL_Init() != HAL_OK) {
        /* HAL_Init failed - red LED blink fast */
        while(1) {
            led_red_on();
            simple_delay(200000);
            led_both_off();
            simple_delay(200000);
        }
    }
    
    /* HAL_Init success - green LED blink 3 times */
    for(int i = 0; i < 3; i++) {
        led_green_on();
        simple_delay(300000);
        led_both_off();
        simple_delay(300000);
    }
    
    /* Step 3: Skip system clock config for now */
    /* SystemClock_Config(); */
    
    /* Step 4: Test if HAL_Delay works with default clock */
    uint32_t step = 0;
    while(1) {
        step++;
        
        switch(step % 4) {
            case 0: led_both_off(); break;
            case 1: led_green_on(); break;
            case 2: led_red_on(); break;
            case 3: led_both_on(); break;
        }
        
        HAL_Delay(500); // Use HAL_Delay instead of simple_delay
    }
}
