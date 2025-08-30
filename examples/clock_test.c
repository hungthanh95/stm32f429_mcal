/**
 * Test with proper system clock configuration
 * Fix HAL_Delay() issue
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
    GPIOG->BSRR = (1 << (13+16)) | (1 << (14+16));
}

static void led_green_on(void)
{
    GPIOG->BSRR = (1 << 13) | (1 << (14+16));
}

static void led_red_on(void)
{
    GPIOG->BSRR = (1 << (13+16)) | (1 << 14);
}

static void led_both_on(void)
{
    GPIOG->BSRR = (1 << 13) | (1 << 14);
}

static void init_gpio(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;
    GPIOG->MODER &= ~((3 << (13*2)) | (3 << (14*2)));
    GPIOG->MODER |= ((1 << (13*2)) | (1 << (14*2)));
    GPIOG->OTYPER &= ~((1 << 13) | (1 << 14));
    GPIOG->PUPDR &= ~((3 << (13*2)) | (3 << (14*2)));
    GPIOG->OSPEEDR &= ~((3 << (13*2)) | (3 << (14*2)));
}

/**
 * @brief  System Clock Configuration
 *         Simple HSI configuration for SysTick to work
 */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    
    /** Configure the main internal regulator output voltage */
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
    
    /** Initializes the RCC Oscillators according to the specified parameters
     * in the RCC_OscInitTypeDef structure. */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        /* Oscillator config failed - red LED blink fast */
        while(1) {
            led_red_on();
            simple_delay(100000);
            led_both_off();
            simple_delay(100000);
        }
    }
    
    /** Initializes the CPU, AHB and APB buses clocks */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
    {
        /* Clock config failed - red LED blink very fast */
        while(1) {
            led_red_on();
            simple_delay(50000);
            led_both_off();
            simple_delay(50000);
        }
    }
    
    /* CRITICAL: Update SystemCoreClock variable after clock change */
    SystemCoreClockUpdate();
    
    /* IMPORTANT: Reconfigure SysTick for HAL_Delay() with updated SystemCoreClock */
    /* Now SystemCoreClock should be 16MHz (HSI) */
    if (SysTick_Config(SystemCoreClock / 1000UL) != 0)
    {
        /* SysTick config failed - red and green alternating fast */
        while(1) {
            led_red_on();
            simple_delay(100000);
            led_green_on();
            simple_delay(100000);
            led_both_off();
            simple_delay(100000);
        }
    }
}

int main(void)
{
    /* Step 1: Init GPIO first */
    init_gpio();
    
    /* Signal we started */
    led_both_on();
    simple_delay(1000000);
    led_both_off();
    simple_delay(500000);
    
    /* Step 2: HAL_Init() */
    if (HAL_Init() != HAL_OK) {
        /* HAL_Init failed */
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
    
    /* Step 3: System clock config */
    SystemClock_Config();
    
    /* Clock config success - both LEDs blink 2 times */
    for(int i = 0; i < 2; i++) {
        led_both_on();
        simple_delay(400000);
        led_both_off();
        simple_delay(400000);
    }
    
    /* Step 4: Test HAL_Delay */
    uint32_t step = 0;
    while(1) {
        step++;
        
        switch(step % 4) {
            case 0: led_both_off(); break;
            case 1: led_green_on(); break;
            case 2: led_red_on(); break;
            case 3: led_both_on(); break;
        }
        
        HAL_Delay(500); // Should work now
    }
}
