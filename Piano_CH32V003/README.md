# Piano CH32V003

Firmware Blink cho CH32V003, viết bằng C với ch32fun. Blink đổi mức GPIO PC4 mỗi 250 ms, dùng oscillator nội và PLL mặc định 48 MHz. PC4 là ngõ ra thử với LED ngoài. Chân vật lý phải tra theo mã chip và sơ đồ board thực tế.

## Môi trường

- Windows x64, VS Code và extension Microsoft C/C++.
- GNU Make 4.4.1, tên lệnh `mingw32-make.exe`. Trên máy đã có tại `C:\Strawberry\c\bin`.
- xPack GNU RISC-V Embedded GCC 14.2.0-3, kiến trúc `rv32ec`, ABI `ilp32e`.
- ch32fun tại commit `b081d9a6f53ab5b4ca6f567f965263d7d8df2592`. `vendor/ch32fun` chứa những file dùng để build và bản Windows của minichlink kèm DLL.
- WCH-LinkE ở chế độ RISC-V cho SWIO. Build cần compiler và Make, còn nạp cần programmer.

Nếu dùng bản ZIP của project, giải nén [xPack Windows x64](https://github.com/xpack-dev-tools/riscv-none-elf-gcc-xpack/releases/tag/v14.2.0-3) vào `.tools`. Đường dẫn đích là `.tools/xpack-riscv-none-elf-gcc-14.2.0-3/bin/riscv-none-elf-gcc.exe`. ZIP xPack đã tải trên máy nằm trong Downloads. SHA-256 của gói Windows đã đối chiếu với [bản phát hành xPack](https://xpack-dev-tools.github.io/riscv-none-elf-gcc-xpack/blog/2024/12/06/riscv-none-elf-gcc-v14-2-0-3-released/) và khớp `9bb15efdeca256532c4a83ce6462c7dc1f9cfebe1f1f43d581b2ad7d077209b6`.

## File và quy trình

| File | Vai trò |
|---|---|
| `blink.c` | Khởi tạo GPIO và phát xung Blink. |
| `funconfig.h` | Chọn HSI + PLL. |
| `Makefile` | Gọi build, startup và linker script của ch32fun. |
| `.vscode/` | VS Code Tasks và cấu hình IntelliSense cục bộ. |
| `vendor/ch32fun/` | Nguồn upstream có revision cố định và công cụ nạp. |

Mở riêng thư mục `Piano_CH32V003` trong VS Code. Dùng **Ctrl+Shift+B** để build hoặc **Tasks: Run Task** để chọn tác vụ.

| Task | Lệnh tương đương tại thư mục project |
|---|---|
| Build | `mingw32-make.exe build` |
| Flash | `mingw32-make.exe flash` |
| Build & Flash | `mingw32-make.exe build` rồi `mingw32-make.exe flash` khi build thành công |
| Clean | `mingw32-make.exe clean` |
| Memory Usage | `mingw32-make.exe memory` |

## Nạp Blink

1. Xác nhận mã chip, chân SWIO và sơ đồ board. Nối GND chung và chân SWIO của WCH-LinkE tới **PD1/SWIO** của MCU. Cấp nguồn theo tài liệu board. Nếu dùng nguồn riêng, chọn kết nối nguồn hoặc chân tham chiếu điện áp theo tài liệu đúng model WCH-LinkE và board.
2. Dùng LED ngoài có điện trở hạn dòng hoặc đo PC4 bằng thiết bị đo sau khi xác nhận ngõ ra rảnh trên board.
3. Chạy `vendor\ch32fun\minichlink\minichlink.exe -C linke -i` để kiểm tra programmer và thông tin target. Chạy task **Build & Flash** khi target sẵn sàng. Task ghi `blink.bin` vào Flash và reboot MCU.
4. Khi cần kiểm chứng read-back, chạy `vendor\ch32fun\minichlink\minichlink.exe -C linke -r blink-readback.bin flash 620 -b` cho đúng bản BIN 620 byte này. Dùng `fc.exe /b blink.bin blink-readback.bin`, rồi quan sát LED hoặc đo xung.

## Kết quả kiểm tra

| Hạng mục | Kết quả |
|---|---|
| Build | ELF32 RISC-V với cờ RVE/RVC, cùng file `blink.bin` và `blink.hex`. Decode HEX cho dữ liệu khớp BIN. |
| Flash linker | 620 / 16.384 byte, tương đương 3,78%. |
| SRAM tĩnh | 0 / 2.048 byte. Linker đặt đáy vùng trống tại `0x20000000` và đỉnh stack tại `0x20000800`. 2.048 byte là dung lượng khả dụng cho stack, còn mức dùng thực tế trên board chưa đo. |
| WCH-LinkE | Driver WCH có sẵn. Windows chưa liệt kê WCH-LinkE đang cắm. Probe trả lỗi khởi tạo. Phần ghi Flash, read-back và LED trên board chờ kiểm thử phần cứng. |

GNU Make tự chọn Git Bash trong lần thử đầu và gặp lỗi tạo signal pipe. Makefile dùng `cmd.exe` và đường dẫn compiler Windows để build độc lập với Git Bash. Nếu VS Code chưa thấy `mingw32-make.exe`, mở lại VS Code từ terminal đã nhận Make hoặc thêm thư mục Make vào PATH của phiên làm việc.

Nếu Windows thấy WCH-LinkRV nhưng minichlink vẫn lỗi, kiểm tra driver trên giao diện lập trình **MI_00** theo [hướng dẫn Windows của ch32fun](https://github.com/cnlohr/ch32fun/wiki/Installation#windows). Máy hiện có WCH-LinkUtility nên chỉ xem xét thay driver sau khi đã xác nhận cần thiết.
