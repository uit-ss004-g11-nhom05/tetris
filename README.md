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

## Tính điểm và level

| Số dòng xoá cùng lúc | Điểm |
|---|---|
| 1 | 100 |
| 2 | 300 |
| 3 | 500 |
| 4 | 800 |

- Cứ xoá đủ 5 dòng thì lên 1 level.
- Mỗi level khối rơi nhanh hơn 50 ms (bắt đầu 500 ms, nhanh nhất 100 ms).
- Điểm, level, số dòng và phím điều khiển hiển thị ở bảng bên phải bàn chơi.

## Quy trình đóng góp

Các thành viên vui lòng đọc [CONTRIBUTING.md](CONTRIBUTING.md) để nắm rõ quy trình làm việc và đóng góp vào dự án.

Theo dõi công việc và tiến độ dự án tại [GitHub Projects](https://github.com/orgs/uit-ss004-g11-nhom05/projects/1).
