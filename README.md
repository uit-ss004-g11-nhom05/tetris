<h1 align="center">Tetris game – Nhóm 05</h1>

Đồ án cuối kỳ môn **Kỹ năng nghề nghiệp** (SS004.G11.CN1.CNTT), Trường Đại học Công nghệ Thông tin – ĐHQG TP.HCM (UIT).

## Build and Run

Phiên bản hiện tại sử dụng các API đặc thù của Windows và được thiết kế để chạy trên Windows.

Biên dịch bằng MinGW-w64:

```bash
g++ -static tetris.cpp -o tetris.exe
```

Chạy game:

```bash
./tetris.exe
```

## Game controls

| Phím | Chức năng |
|---|---|
| `a` | Di chuyển sang trái |
| `d` | Di chuyển sang phải |
| `x` | Di chuyển xuống nhanh |
| `w` | Xoay khối 90° theo chiều kim đồng hồ |
| `q` | Thoát game |

## Tài liệu

- [Thiết kế kỹ thuật](docs/technical-design.md)
- [Hướng dẫn build](docs/build.md) (MinGW, MSVC, Linux/Wine)

## Quy trình đóng góp

Các thành viên vui lòng đọc [CONTRIBUTING.md](CONTRIBUTING.md) để nắm rõ quy trình làm việc và đóng góp vào dự án.

Theo dõi công việc và tiến độ dự án tại [GitHub Projects](https://github.com/orgs/uit-ss004-g11-nhom05/projects/1).
