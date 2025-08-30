

# STM32F4 AUTOSAR MCAL Unit Tests

## 1. Tổng quan
- Bộ unit test cho AUTOSAR MCAL STM32F4, tập trung vào kiểm thử tự động các module driver.
- Sử dụng Google Test (gtest/gmock) cho kiểm thử chuyên nghiệp, có mock cho HAL/DET.
- Cấu trúc folder đã được tối ưu, chỉ giữ lại file cần thiết, dễ mở rộng cho các module khác.

---

## 2. Cấu trúc thư mục
```
test/UT/
├── modules/Port/           # Test Port (Google Test & Simple)
├── modules/Dio/            # Test Dio (Simple)
├── modules/Can/            # Test Can (Simple)
├── modules/Mcu/            # Test Mcu (Simple)
├── common/mocks/           # Mock HAL, DET
├── build/                  # Build artifacts
├── docs/                   # Tài liệu tổng hợp
├── scripts/                # (Có thể xóa nếu không cần report)
├── Makefile_gtest          # Build Google Test
├── Makefile_nogtest        # Build Simple Test
├── run_UT.bat              # Chạy test (Google Test/Simple)
└── README.md               # Tài liệu này
```

---

## 3. Cách hoạt động của Google Test (GTest)
- Sử dụng file `test_port.cpp` với các macro `TEST_F`, `SetUp`, `TearDown` để định nghĩa test case.
- Mock framework cho phép kiểm tra số lần gọi hàm, giá trị truyền vào, trạng thái lỗi.
- Build và chạy test qua `Makefile_gtest` hoặc script `run_UT.bat Port gtest`.
- Output chi tiết, dễ debug, phù hợp tích hợp CI/CD.

---

## 4. Hướng dẫn tích hợp module mới vào GTest
1. Tạo folder mới trong `modules/<Module>/` (ví dụ: `modules/Dio/`).
2. Tạo file test mới, ví dụ: `test_dio.cpp` với cấu trúc tương tự `test_port.cpp`.
3. Định nghĩa test fixture class, các hàm test với macro `TEST_F`.
4. Thêm mock nếu cần (nên đặt ở `common/mocks/`).
5. Thêm target build vào `Makefile_gtest`.
6. Chạy test: `run_UT.bat Dio gtest` hoặc build trực tiếp qua makefile.

---

## 5. Hướng dẫn chạy test và xuất báo cáo

### Chạy test Port với Google Test
```cmd
cd test\UT
run_UT.bat Port gtest
```

### Chạy test Port với Simple Test (không cần dependency ngoài)
```cmd
run_UT.bat Port
```

### Clean build
```cmd
mingw32-make -f Makefile_gtest clean
```

### Xuất báo cáo HTML (nếu còn giữ script)
```cmd
cd test\UT\scripts
python generate_html_report.py
```
- Hoặc chạy batch: `generate_reports.bat`
- Kết quả sẽ xuất ra file HTML trong thư mục hiện tại hoặc build/reports

> **Lưu ý:** Nếu đã xóa folder scripts thì bỏ qua phần này.

---

## 6. Tình trạng hiện tại
- Đã tạo 20 test case cho Port module (Google Test), pass 15/20 (75%).
- Mock framework hoạt động tốt, kiểm tra được call count, error code, trạng thái HAL/DET.
- Đã clean toàn bộ folder, chỉ giữ lại file cần thiết.

**Các test fail hiện tại:**
1. Port_Init_ConfiguresPinsCorrectly
2. Port_SetPinDirection_UninitializedModule_DetError
3. Port_RefreshPortDirection_UninitializedModule_DetError
4. Port_RefreshPortDirection_OnlyRefreshesNonChangeablePins
5. Port_SetPinMode_UninitializedModule_DetError

---

## 7. Kế hoạch tiếp theo
- Fix 5 test fail còn lại cho Port (mock/logic alignment)
- Tạo test cho các module còn lại: Dio, Can, Mcu (theo mẫu Port)
- Tích hợp CI/CD nếu cần
- Có thể xóa folder legacy/scripts/docs khi đã ổn định

---

**Mọi thắc mắc hoặc cần hướng dẫn thêm, xem chi tiết trong docs/COMPLETE_DOCUMENTATION.md hoặc liên hệ maintainer.**
