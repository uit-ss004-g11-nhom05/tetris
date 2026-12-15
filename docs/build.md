# Build

## Yêu cầu

- Windows (dự án dùng `<windows.h>` và `<conio.h>`). Trên Linux có thể chạy qua Wine, xem mục [Linux](#linux-tùy-chọn) bên dưới.
- Trình biên dịch hỗ trợ C++17 (các lệnh bên dưới dùng `-std=c++17`).
- Unit test (xem mục [Unit test](#unit-test)) không dùng `<windows.h>` nên biên dịch và chạy được trên cả Linux bằng `g++` thường.

Chạy các lệnh dưới đây tại **thư mục gốc (root) của dự án** (`tetris/`), không phải trong `docs/`.

## Windows

**MinGW (g++):**

```bash
g++ -std=c++17 -Wall -Wextra src/*.cpp -o tetris.exe
./tetris.exe
```

**MSVC** (mở *Developer Command Prompt for VS*):

```bat
cl /EHsc /std:c++17 src\*.cpp /Fe:tetris.exe
tetris.exe
```

## Linux (tùy chọn)

Biên dịch chéo bằng MinGW-w64 và chạy bằng Wine:

```bash
x86_64-w64-mingw32-g++ -std=c++17 -static src/*.cpp -o tetris.exe
wine tetris.exe
```

Cờ `-static` nối thư viện chuẩn của MinGW vào thẳng file `.exe`, nên không cần thêm DLL khi chạy bằng Wine.

## Unit test

Unit test kiểm soát hồi quy ở các phần logic thuần túy (`Board`, `Block`, `GameStats`). Phần gắn với console (`Game`, `Renderer`, `Audio`) không có unit test, kiểm tra bằng cách chơi thử.

Test nằm trong `tests/`, mỗi file là một chương trình riêng. Chạy tại thư mục gốc:

```bash
g++ -std=c++17 -Wall -Isrc tests/test_game_stats.cpp src/GameStats.cpp -o test_game_stats.exe
./test_game_stats.exe

g++ -std=c++17 -Wall -Isrc tests/test_board.cpp src/Board.cpp src/Block.cpp -o test_board.exe
./test_board.exe

g++ -std=c++17 -Wall -Isrc tests/test_block.cpp src/Block.cpp src/Board.cpp -o test_block.exe
./test_block.exe
```

Khi kiểm tra thành công, chương trình in tên file test kèm thông báo `ALL TESTS PASSED`. Nếu có lỗi, chương trình in tên file, số dòng và biểu thức của từng kiểm tra thất bại (`FAIL <file>:N: <expression>`).

Thêm test mới: viết một hàm `void hanh_vi_kiem_thu()` trong file test tương ứng, sử dụng `CHECK(...)` hoặc `CHECK_FALSE(...)`, rồi **gọi hàm đó trong `main()`** của file để test được thực thi.
