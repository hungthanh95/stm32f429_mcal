/**
 * Ultra Simple LED Test - No MCAL, no HAL
 * Direct register access only
 */

#include "stm32f4xx.h"

/* Ultra simple delay using CPU cycles */
static void simple_delay(uint32_t count)
{
    volatile uint32_t i;
    for(i = 0; i < count; i++) {
        __NOP();
    }
}

int main(void)
{
    /* Enable GPIOG clock directly */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;
    
    /* Configure PG13 (LD4) and PG14 (LD3) as output */
    GPIOG->MODER &= ~((3 << (13*2)) | (3 << (14*2))); // Clear mode bits
    GPIOG->MODER |= ((1 << (13*2)) | (1 << (14*2)));  // Set as output
    
    /* Configure as push-pull, no pull-up/down, low speed */
    GPIOG->OTYPER &= ~((1 << 13) | (1 << 14));        // Push-pull
    GPIOG->PUPDR &= ~((3 << (13*2)) | (3 << (14*2))); // No pull
    GPIOG->OSPEEDR &= ~((3 << (13*2)) | (3 << (14*2))); // Low speed
    
    /* Infinite loop - alternate LEDs */
    uint32_t counter = 0;
    
    while(1) {
        counter++;
        
        if((counter % 4) == 0) {
            // Both LEDs off
            GPIOG->BSRR = (1 << (13+16)) | (1 << (14+16)); // Reset bits
        }
        else if((counter % 4) == 1) {
            // LD4 (PG13) on, LD3 (PG14) off
            GPIOG->BSRR = (1 << 13) | (1 << (14+16));
        }
        else if((counter % 4) == 2) {
            // LD4 (PG13) off, LD3 (PG14) on
            GPIOG->BSRR = (1 << (13+16)) | (1 << 14);
        }
        else {
            // Both LEDs on
            GPIOG->BSRR = (1 << 13) | (1 << 14);
        }
        
        simple_delay(1000000); // ~0.5 second delay
    }
}
