# den_giao_thong_co3009

BTL môn Vi xử lý – Vi điều khiển (CO3009): hệ thống đèn giao thông cho ngã tư 2 tuyến đường trên mạch XNUCLEO-F103RB (STM32F103RB), viết bằng STM32CubeIDE + HAL.

## Chức năng

- Chạy trên cooperative scheduler (mảng task, Delay tương đối, `SCH_Update` O(1), hỗ trợ one-shot), tick 10 ms từ TIM2
- 3 chế độ: AUTO, MANUAL, TUNING (máy trạng thái không gọi HAL trực tiếp, chỉ gọi qua module button / traffic_light / software_timer)
- AUTO: R1-G2 → R1-A2 → G1-R2 → A1-R2, mặc định Đỏ 5 s, Xanh 3 s, Vàng 2 s
- MANUAL: bấm D8 để qua trạng thái đèn kế tiếp
- TUNING: chỉnh Đỏ / Xanh / Vàng (1–99 s), ràng buộc Đỏ = Xanh + Vàng
- Chống dội nút, nhấn giữ để tăng giảm nhanh, tự dò mức tích cực của nút lúc khởi động

## Cách dùng

| Nút | AUTO | MANUAL | TUNING |
|---|---|---|---|
| D7 | sang MANUAL | sang TUNING | xác nhận (hợp lệ thì về AUTO) |
| D8 | – | trạng thái đèn kế tiếp | chọn Đỏ → Xanh → Vàng |
| D9 | – | – | tăng 1 s (giữ để lặp) |
| D10 | – | – | giảm 1 s (giữ để lặp) |

- Không nhấn nút nào lúc cấp nguồn hoặc nạp, vì firmware đọc mức nghỉ của nút ở thời điểm đó
- Không có LCD nên TUNING báo bằng màu nháy: hai tuyến nháy theo màu đèn đang chọn
- Xác nhận sai (Đỏ ≠ Xanh + Vàng): hai tuyến nháy Đỏ nhanh 3 lần, giữ thời gian cũ
- Ví dụ đổi sang Đỏ 6, Xanh 4, Vàng 2: vào TUNING, chọn Đỏ bấm D9 một lần, D8 sang Xanh bấm D9 một lần, D7 xác nhận

## Phần cứng

- Đèn: D3 (PB3), D4 (PB5) cho tuyến 1; D5 (PB4), D6 (PB10) cho tuyến 2
- Tín hiệu (A, B): (0,0) tắt, (1,0) xanh, (0,1) vàng, (1,1) đỏ
- Nút: D7 (PA8), D8 (PA9), D9 (PC7), D10 (PB6)
- I2C1: PB8 (SCL), PB9 (SDA), remap

## Build và nạp

1. `git clone https://github.com/phunguyenkoromoro/den_giao_thong_co3009.git`
2. STM32CubeIDE → File → Open Projects from File System → chọn thư mục `trafficlight`
3. Build (Ctrl + B), Debug As → STM32 C/C++ Application, nhấn Resume

## Tiến độ

- [x] Cấu hình GPIO, I2C1, TIM2 (CubeMX)
- [x] Scheduler O(1) hỗ trợ one-shot
- [x] Software timer, button (chống dội, nhấn giữ), module đèn
- [x] Máy trạng thái AUTO, MANUAL, TUNING
- [x] Kiểm thử trên mạch: 3 chế độ, TUNING hợp lệ và sai
- [x] Báo cáo PDF
- [ ] LCD + DHT20 trên mạch

## Ghi chú về LCD và DHT20

Driver LCD (PCF8574, 0x21) và DHT20 (0x38) đã viết và test với I2C giả, nhưng trên mạch của em bus I2C không phản hồi: kiểm tra thanh ghi I2C1 và remap đúng, quét 112 địa chỉ bằng I2C phần cứng và bit-bang đều không có ACK, các repo khác chạy trên cùng thiết lập cũng vậy. Nên cờ `USE_LCD` trong `global.h` để 0, các hàm LCD và `sensor_update` trả về ngay. Khi I2C chạy được, đặt `USE_LCD` thành 1 là bật lại.
