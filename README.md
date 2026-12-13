<h1 align="center">Tetris game – Nhóm 05</h1>

Đồ án cuối kỳ môn **Kỹ năng nghề nghiệp** (SS004.G11.CN1.CNTT), Trường Đại học Công nghệ Thông tin – ĐHQG TP.HCM (UIT).

## Game controls
Các phím điều khiển bằng chữ cái không phân biệt chữ hoa và chữ thường.

| Phím | Chức năng |
|---|---|
| `A` / `←` | Di chuyển sang trái |
| `D` / `→` | Di chuyển sang phải |
| `X` / `↓` | Di chuyển xuống nhanh |
| `W` / `↑` | Xoay khối 90° theo chiều kim đồng hồ |
| `Q` | Thoát game |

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
- Ô **NEXT** trong bảng bên phải cho xem trước khối sẽ rơi tiếp theo; mỗi loại khối có một màu riêng.

## Điểm cao

- Top 5 điểm cao (tên, điểm) lưu trong file `highscore.txt` cạnh file `tetris.exe`, tự tạo ở lần đầu có điểm.
- Bảng điểm cao hiện ở màn hình mở đầu và khi kết thúc ván; lọt top 5 thì game hỏi tên (tối đa 12 ký tự).

## Tài liệu

- [Thiết kế kỹ thuật](docs/technical-design.md)
- [Hướng dẫn build](docs/build.md) (MinGW, MSVC, Linux/Wine)

## Quy trình đóng góp

Các thành viên vui lòng đọc [CONTRIBUTING.md](CONTRIBUTING.md) để nắm rõ quy trình làm việc và đóng góp vào dự án.

Theo dõi công việc và tiến độ dự án tại [GitHub Projects](https://github.com/orgs/uit-ss004-g11-nhom05/projects/1).
