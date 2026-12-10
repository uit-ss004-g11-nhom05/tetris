# Build

## Yêu cầu

- Windows (dự án dùng `<windows.h>` và `<conio.h>`).
- Trình biên dịch hỗ trợ C++14 trở lên (cần `std::make_unique`).

Chạy các lệnh dưới đây tại **thư mục gốc của dự án** (`tetris/`), không phải trong `docs/`.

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
