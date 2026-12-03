# PREVIEW-01 · Kiến trúc Piano CH32V003

## Bản Nano đã kiểm tra

`BLINK2.ino` chạy pipeline mỗi 1 ms. Nó đọc 8 phím active-low, debounce từng bit 25 ms, gửi trạng thái ổn định sang record, đọc nút Record D11 và Metronome A0, rồi chọn nguồn nốt và cập nhật âm thanh. `record.cpp` giữ state machine, timeline và LED. `audio.cpp` chọn nốt thấp nhất trong mask và ưu tiên cảnh báo, metronome, rồi nốt piano.

Arduino CLI build lại sketch vào thư mục tạm cho kết quả 4.042 byte Flash và 786 byte SRAM tĩnh trên ATmega328P. Đây là mốc Nano. Kích thước firmware Piano CH32V003 sẽ có sau khi port.

## Phương án đề xuất

| Khối | Triển khai |
|---|---|
| `main.c` | Khởi tạo HSI + PLL 48 MHz, SysTick 1 ms, quét input rồi chạy record, playback và audio. Chỉ lấy mẫu và xử lý trạng thái trong main loop. |
| `input.c/.h` | Đọc ADC 10 bit, phân loại giữa các khoảng của phím và trạng thái thả hết. Debounce phím và hai nút GPIO active-low trong 25 ms. |
| `record.c/.h` | State machine C với bốn trạng thái IDLE, RECORDING, READY, PLAYING. Buffer SRAM và delta time, LED cập nhật theo thời gian. |
| `audio.c/.h` | PWM TIM1 CH4 ở PC4. Giữ bảng Dô–Đố 262, 294, 330, 349, 392, 440, 494 và 523 Hz. Giữ thứ tự ưu tiên cảnh báo → metronome → piano. |
| `Makefile` | Chuyển target mặc định sang Piano khi duyệt port. Giữ Blink để kiểm tra board khi cần. |

Dữ liệu đi qua ADC/GPIO → debounce → mask ổn định và cạnh nút → record hoặc playback → chọn tần số → PWM. LED sáng khi bắt đầu ghi, đổi trạng thái mỗi 500 ms và tắt khi dừng. Metronome bật là có nhịp ngay, sau đó mỗi 600 ms và mỗi xung 30 ms ở 500 Hz. Giữ cảnh báo 1 kHz ở hai cửa sổ 0–35 ms và 75–110 ms, rồi trở về âm đang phát.

TIM1 dùng tick 1 MHz từ clock timer 48 MHz với PSC = 47. Tính period theo số nguyên, ARR = period − 1 và CCR4 xấp xỉ period / 2. Ví dụ 262 Hz có period 3.817 tick. Khi silence, đưa ngõ ra về mức thấp.

## Pinout đề xuất

| Chức năng | GPIO | Peripheral hoặc chế độ |
|---|---|---|
| Ladder phím | PA2 | ADC_IN0 |
| Record | PC1 | Input pull-up |
| Metronome | PD4 | Input pull-up |
| Âm thanh | PC4 | TIM1_CH4 mặc định |
| LED trạng thái | PD6 | Output |
| Nạp và debug | PD1 | SWIO dành riêng |

Đây là tên GPIO, dùng để duyệt chức năng. Chốt số chân vật lý và cách đi dây sau khi xác nhận mã in trên chip hoặc sơ đồ breakout. Trên SOP8 có GPIO cùng chia chân vật lý. Bản đề xuất chỉ dùng một GPIO trong từng nhóm chân chia sẻ và dùng HSI để PA2 rảnh cho ADC. Tham chiếu [datasheet CH32V003 của WCH](https://www.wch-ic.com/downloads/CH32V003DS0_PDF.html).

## ADC ladder và nhấn nhiều phím

Thử ladder một ADC, một điện trở kéo lên và các nấc nối GND qua từng công tắc. Sắp các nấc sao cho khi giữ nhiều phím, nấc gần đầu ADC hơn sẽ chi phối điện áp theo thứ tự ưu tiên của Nano. Đầu ra decoder là mask one-hot của nốt đang được chọn hoặc 0. Dùng khoảng ADC đo được trên board để đặt ngưỡng, có vùng trống giữa các khoảng, và đưa mẫu hợp lệ vào debounce. Nếu số đọc nằm ngoài các khoảng liên tục 25 ms thì đề xuất chuyển về không phím để tránh phát nhầm nốt.

Ví dụ giữ Dô, nhấn thêm Mi, rồi thả Dô. Nano ghi cả lúc Mi được nhấn trong khi vẫn phát Dô. Ladder dự kiến tiếp tục đọc Dô trong lúc giữ cả hai phím và chỉ ghi lần chuyển sang Mi khi thả Dô. Playback vẫn có thể tái tạo chuỗi nốt nghe được sau khi xác minh ladder và debounce trên mạch. Số event và thời điểm chuyển nốt trong một số trường hợp bấm chồng sát nhau có thể khác.

Nếu cần giữ nguyên mask và thời điểm thay đổi từng phím, chọn phần cứng đọc độc lập hoặc thử hai ladder 4 phím mã hóa tổ hợp trên package đủ chân. Hai ladder vẫn cần chứng minh 16 mức trên từng kênh có khoảng cách đủ lớn dưới sai số điện trở, nhiễu và nhiều mẫu board. Một ADC 10 bit phân biệt đủ 256 tổ hợp chỉ có trung bình khoảng bốn mã ADC giữa các mức nếu dùng toàn dải.

## Record và bộ nhớ

- Trình tự nút giữ như Nano. Bấm lần lượt để ghi, dừng và phát. Bỏ qua nút Record trong playback, và xóa buffer khi chạy hết. Metronome hoạt động độc lập.
- Mỗi lần mask ổn định đổi, lưu delta ms từ event trước và mask mới. Nếu bắt đầu trong lúc đang giữ nốt, tạo event delta 0. Giữ thời lượng toàn bản ghi riêng để phát đúng khoảng im lặng ở cuối. Nếu kích hoạt playback sau một tick bị trễ, xử lý tất cả event đã đến hạn.
- Chọn hai mảng `uint32_t delta_ms[128]` và `uint8_t key_mask[128]` cho prototype. Tổng 640 byte, tránh padding từng struct và giữ đủ 128 event khi khoảng cách lớn hơn 65.535 ms. Buffer đầy tự dừng, giữ đoạn đã thu và báo hai tiếng. Reset xóa dữ liệu.
- Dự toán SRAM tĩnh khoảng 768–832 byte kể cả buffer. Dành ngân sách kiểm chứng stack ban đầu 256 byte và đo lại từ ELF/map, call path và dấu mức dùng stack trên board. Ngưỡng pass là Flash dưới 16 KB và SRAM đủ cho dữ liệu lẫn stack. Những con số Piano hiện là dự toán.

## Tiêu chí kiểm chứng sau khi duyệt

1. Host harness đưa chuỗi GPIO HIGH/LOW, mẫu ADC và thời gian qua đường input, debounce và loop thật. Assert bounce, nút Record ba lần, playback bỏ qua ngõ vào trực tiếp, mốc phát và xóa, khoảng im lặng dài, các nấc ADC khi bấm chồng, metronome độc lập, LED và đủ 128 event.
2. Build bằng xPack và xác nhận ELF/BIN/HEX, memory map, kích thước buffer và headroom dành cho stack. Kiểm tra khả năng phục hồi sau tick trễ hoặc thời gian quay vòng bằng mốc unsigned.
3. Trên board, đo ADC khi không nhấn, từng phím, các cặp chồng phím và khi nhả phím. Đo PWM, thử loa/buzzer, metronome, cảnh báo, LED và xác nhận nạp qua SWIO. Kết quả board được báo cùng model chip và board đã thử.
