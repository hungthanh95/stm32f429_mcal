# STM32F4 MCO (Main Clock Output) - Clock Measurement Guide

## Tổng quan

STM32F4 có 2 chân **MCO (Main Clock Output)** cho phép xuất tín hiệu clock ra ngoài để đo bằng oscilloscope hoặc frequency counter. Điều này rất hữu ích để verify tần số clock thực tế của hệ thống.

## Chân MCO trên STM32F429

| MCO | Chân | Mô tả |
|-----|------|-------|
| MCO1 | **PA8** | Main Clock Output 1 |
| MCO2 | **PC9** | Main Clock Output 2 |

## Nguồn Clock có thể xuất

### MCO1 Sources:
- **HSI** (16MHz): Clock nội bộ cao tốc
- **HSE** (8MHz): Clock ngoại cao tốc từ crystal
- **PLL** (lên đến 100MHz): Clock từ PLL
- **PLL/2**: PLL chia 2

### MCO2 Sources:
- **HSE** (8MHz): Clock ngoại cao tốc
- **PLL** (lên đến 100MHz): Clock từ PLL
- **SYSCLK**: System clock
- **PLL/2**: PLL chia 2

## Prescaler (Bộ chia tần)

Cả MCO1 và MCO2 đều có thể chia tần:
- **÷1**: Không chia
- **÷2**: Chia đôi
- **÷3**: Chia 3
- **÷4**: Chia 4
- **÷5**: Chia 5

## Cách sử dụng trong code

### 1. Cấu hình MCO1 xuất HSI (16MHz)
```c
// Xuất HSI 16MHz ra PA8
Mcu_ConfigMco(MCU_MCO1, MCU_MCO_SRC_HSI, MCU_MCO_PRESCALER_1);
```

### 2. Cấu hình MCO1 xuất PLL chia 4
```c
// Xuất PLL/4 ra PA8 (25MHz nếu PLL=100MHz)
Mcu_ConfigMco(MCU_MCO1, MCU_MCO_SRC_PLL, MCU_MCO_PRESCALER_4);
```

### 3. Cấu hình MCO2 xuất HSE chia 2
```c
// Xuất HSE/2 ra PC9 (4MHz nếu HSE=8MHz)
Mcu_ConfigMco(MCU_MCO2, MCU_MCO_SRC_HSE, MCU_MCO_PRESCALER_2);
```

### 4. Tắt MCO
```c
Mcu_DisableMco(MCU_MCO1);
Mcu_DisableMco(MCU_MCO2);
```

## Ví dụ thực tế

### Đo System Clock (100MHz)
```c
// Xuất SYSCLK ra PC9
Mcu_ConfigMco(MCU_MCO2, MCU_MCO_SRC_PLL, MCU_MCO_PRESCALER_1);
// Đo PC9 sẽ thấy 100MHz
```

### Đo HSI Clock (16MHz)
```c
// Xuất HSI ra PA8
Mcu_ConfigMco(MCU_MCO1, MCU_MCO_SRC_HSI, MCU_MCO_PRESCALER_1);
// Đo PA8 sẽ thấy 16MHz
```

### Đo HSE Clock (8MHz)
```c
// Xuất HSE ra PC9
Mcu_ConfigMco(MCU_MCO2, MCU_MCO_SRC_HSE, MCU_MCO_PRESCALER_1);
// Đo PC9 sẽ thấy 8MHz
```

## Kết nối Oscilloscope

1. **Probe Ground**: Kết nối ground của oscilloscope với GND của board
2. **Probe Signal**:
   - Cho MCO1: Kết nối probe vào **PA8**
   - Cho MCO2: Kết nối probe vào **PC9**
3. **Settings**:
   - **Coupling**: AC hoặc DC
   - **Scale**: Điều chỉnh voltage scale (thường 1V/div)
   - **Timebase**: Điều chỉnh timebase cho phù hợp với tần số

## Tần số dự kiến

| Nguồn Clock | Tần số gốc | Ví dụ đo được |
|-------------|------------|----------------|
| HSI | 16MHz | 16.000MHz |
| HSE | 8MHz | 8.000MHz |
| PLL (100MHz) | 100MHz | 100.000MHz |
| PLL/4 | 25MHz | 25.000MHz |
| HSE/2 | 4MHz | 4.000MHz |

## Lưu ý quan trọng

1. **Đừng kết nối trực tiếp**: Không kết nối MCO pins với nguồn điện hoặc ground
2. **Sử dụng probe**: Luôn dùng oscilloscope probe với ground connection
3. **Check voltage**: Tín hiệu MCO thường là 3.3V CMOS level
4. **Frequency limit**: Oscilloscope cần hỗ trợ tần số đo được (tối thiểu 100MHz)
5. **Loading effect**: Kết nối probe có thể ảnh hưởng nhẹ đến tần số

## Troubleshooting

### Không thấy tín hiệu
- Kiểm tra chân kết nối đúng (PA8/PC9)
- Verify code đã gọi `Mcu_ConfigMco()` thành công
- Check GPIO alternate function configuration

### Tần số sai
- Verify SystemCoreClock đã được update đúng
- Check prescaler setting
- Đảm bảo clock source đã được enable

### Tín hiệu nhiễu
- Sử dụng shorter probe cable
- Thêm decoupling capacitor gần chân MCO
- Check power supply stability

## Integration Test

MCU Integration Tests bao gồm test MCO functionality:

```bash
cd test/IT/Mcu
make clean && make
make flash
```

Test sẽ verify:
- ✅ MCO1 configuration với các clock source
- ✅ MCO2 configuration với prescaler
- ✅ MCO enable/disable functionality
- ✅ Error handling cho invalid parameters

## Example Code

Xem file `examples/mco_example.c` để có ví dụ hoàn chỉnh về cách sử dụng MCO để đo các loại clock khác nhau.
