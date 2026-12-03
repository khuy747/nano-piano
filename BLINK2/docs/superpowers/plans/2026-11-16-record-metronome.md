# Kế hoạch LED Record và metronome

**Mục tiêu:** Khi Record bật, LED ngoài nhấp nháy và buzzer phát phách 60 BPM; khi tắt, LED và tiếng phách dừng.

**Kiến trúc:** Một module C++ nhỏ dùng `millis()` điều phối LED và phách. Sketch điều khiển trạng thái Record, cập nhật module và in Serial để debug. Dùng `tone()` để thử tiếng phách.

**Thiết bị:** Arduino Nano ATmega328P, Arduino AVR core, Arduino CLI; mô phỏng bằng Uno trên Tinkercad.

## Phạm vi và quy ước

- Tên hàm mới viết thường hoàn toàn, dùng snake_case, ví dụ `record_begin()`. Biến mới dùng camelCase, kiểu PascalCase, hằng số UPPER_SNAKE_CASE. Tên API Arduino và các hàm hiện có giữ nguyên.
- Chưa dùng RTOS, chưa tự tạo xung âm thanh, chưa ghi dữ liệu hoặc triển khai polyphony.
- Không thay đổi debounce, `readKeys()` hoặc folder `T07_Metronome60`. Không dùng Beat LED; Serial chỉ để debug.
- Không dùng `delay()`. Giữ Timer0 cho `millis()`; Arduino AVR dùng Timer2 cho `tone()`. Tìm hiểu timer và interrupt ở bước sau.
- Project hiện không phải Git repository, không có bước commit.

## Lựa chọn tạm để thử nghiệm

- LED Record **ngoài D10**, mắc nối tiếp điện trở hạn dòng; buzzer tempo thụ động D12; nút thử Record D11 nối GND, cấu hình INPUT_PULLUP. D2–D8 dành cho phím đàn và D9 cho buzzer nhạc.
- LED sáng ngay khi bật Record, đảo trạng thái mỗi 500 ms. Phách đầu sau 1000 ms, sau đó cách 1000 ms; số phách 1–4 lặp lại.
- Tiếng phách tạm chọn **500 Hz trong 30 ms**: trầm hơn và ngắn hơn mức đề xuất trước 1000 Hz / 50 ms. Điều chỉnh sau khi nghe thực tế.
- Chỉ thử tempo khi không phát nhạc; hai buzzer không làm `tone()` tiêu chuẩn phát được hai âm cùng lúc.
- Các phím đàn hiện dùng INPUT và logic nhấn LOW; cần mạch kéo ngoài phù hợp nếu kiểm tra phần phím. Không sửa cấu hình phím trong plan.

## Task 1: Module Record

**File dự kiến:** tạo `BLINK2/record.h` và `BLINK2/record.cpp`.

**Giao diện:**

- `void record_begin(uint8_t ledPin, uint8_t buzzerPin)`: cấu hình thiết bị.
- `void record_set(bool enabled, uint32_t nowMs)`: đổi trạng thái Record; chỉ khởi động lại thời gian khi trạng thái thay đổi. Khi tắt, tắt LED và gọi `noTone()` cho buzzer tempo.
- `uint8_t record_update(uint32_t nowMs)`: cập nhật LED, phát phách; trả 0 hoặc số phách mới 1–4 để debug.

- [ ] Cài đặt ba hàm, dùng thời điểm được truyền vào và `tone()` 500 Hz / 30 ms; tránh chờ chặn.
- [ ] Giữ mốc chu kỳ để hạn chế trôi; nếu cập nhật trễ qua nhiều chu kỳ, cập nhật đúng pha LED và đếm phách, phát tối đa một tiếng mới, không phát dồn các tiếng cũ. Dùng phép trừ số không dấu để xử lý `millis()` tràn.
- [ ] Kiểm tra tích hợp theo Task 2. Khi tắt Record giữa tiếng phách, LED và buzzer phải tắt; bật lại bắt đầu phách 1 sau 1 giây.

## Task 2: Kiểm thử tích hợp

**File dự kiến:** sửa `BLINK2/BLINK2.ino` để thêm kiểm thử tối thiểu. Giữ code đọc phím và audio hiện có.

- [ ] Trong `setup()`, khởi tạo Serial 115200, nút D11 INPUT_PULLUP và gọi `record_begin(10, 12)`.
- [ ] Trong `loop()`, debounce riêng nút D11 25 ms và chỉ đổi trạng thái ở cạnh nhấn; gọi `record_update()` thường xuyên. Serial chỉ in khi Record đổi trạng thái hoặc có phách.
- [ ] Chạy `arduino-cli compile --fqbn arduino:avr:nano .\\BLINK2` và `arduino-cli compile --fqbn arduino:avr:uno .\\BLINK2` từ thư mục project; cả hai biên dịch thành công.
- [ ] Kiểm tra ban đầu LED tắt, không tiếng; khi bật, LED đổi sau mỗi 500 ms và nghe phách mỗi 1000 ms, Serial in 1, 2, 3, 4, 1.
- [ ] Giữ và tạo dội nút: một lần nhấn hợp lệ chỉ đổi trạng thái một lần. Tắt trong lúc đang phát và bật lại để kiểm tra trạng thái ban đầu.
- [ ] Kiểm tra `millis()` tràn, cập nhật trễ và nhiều chu kỳ; không phát dồn, báo độ trễ quan sát được. Ghi rõ phần nào đã kiểm tra bằng mô phỏng, phần nào bằng Nano thật.

## Giới hạn

`readKeys()` hiện chưa được gọi trong `loop()`; việc kiểm thử phím thuộc bước riêng. Chưa phát đồng thời tiếng đàn và tempo. Mô phỏng không thay thế đo thời gian trên Nano thật.
