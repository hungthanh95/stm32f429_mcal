/*
 * Simple DIO Tests - No Google Test
 */
#include <stdio.h>
#include <string.h>

extern "C" {
#include "Dio.h"
}
#include "../../common/mocks/mock_stm32f4_hal.h"
#include "../../common/mocks/mock_det.h"

static int total=0, passed=0, failed=0;
#define TEST(name) do{ printf("Running: %s ... ", name); total++; }while(0)
#define OK() do{ puts("PASSED"); passed++; return; }while(0)
#define FAIL(msg) do{ printf("FAILED: %s\n", msg); failed++; return; }while(0)
#define ASSERT_EQ(exp,act) do{ if((exp)!=(act)){ char b[128]; sprintf(b,"exp=%d got=%d",(int)(exp),(int)(act)); FAIL(b);} }while(0)

static void test_dio_read_write_channel() {
    TEST("Dio_ReadWriteChannel_Basic");
    mock_hal_reset();
    mock_det_reset();

    Dio_Init(&Dio_Config);

    /* Write HIGH to LD4 (mapped to PG13) then read back via IDR */
    Dio_WriteChannel(DIO_CHANNEL_LD4_GREEN, STD_HIGH);
    ASSERT_EQ(1, mock_hal_state.hal_gpio_write_pin_call_count);
    ASSERT_EQ(GPIOG, mock_hal_state.last_gpio_port);

    /* Simulate pin high in IDR and read */
    GPIOG->IDR |= (1u << 13);
    Dio_LevelType lvl = Dio_ReadChannel(DIO_CHANNEL_LD4_GREEN);
    ASSERT_EQ(STD_HIGH, lvl);
    OK();
}

static void test_dio_flip_channel() {
    TEST("Dio_FlipChannel_Toggles");
    mock_hal_reset();
    mock_det_reset();

    Dio_Init(&Dio_Config);

    /* Ensure pin low initially */
    GPIOG->IDR &= ~(1u << 13);
    GPIOG->ODR &= ~(1u << 13);

    Dio_LevelType prev = Dio_FlipChannel(DIO_CHANNEL_LD4_GREEN);
    ASSERT_EQ(STD_LOW, prev);
    ASSERT_EQ(1, mock_hal_state.hal_gpio_toggle_pin_call_count);
    OK();
}

int main(){
    printf("\n=== DIO simple tests ===\n");
    test_dio_read_write_channel();
    test_dio_flip_channel();

    printf("\nSummary: total=%d passed=%d failed=%d\n", total, passed, failed);
    return failed==0 ? 0:1;
}
