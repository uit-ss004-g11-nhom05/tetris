<h1 align="center">Tetris game – Nhóm 05</h1>

- Giảng viên hướng dẫn: ThS. Nguyễn Văn Toàn
- Đồ án cuối kỳ môn <strong>Kỹ năng nghề nghiệp</strong> (SS004.G11.CN1.CNTT), Trường Đại học Công nghệ Thông tin – ĐHQG TP.HCM (UIT)

## Game controls
Các phím điều khiển bằng chữ cái không phân biệt chữ hoa và chữ thường.

| Phím | Chức năng |
|---|---|
| `A` / `←` | Di chuyển sang trái |
| `D` / `→` | Di chuyển sang phải |
| `X` / `↓` | Di chuyển xuống nhanh |
| `W` / `↑` | Xoay khối 90° theo chiều kim đồng hồ |
| `Q` | Thoát game |
| `P` | Tạm dừng / tiếp tục game |

- Màn hình mở đầu: `P` hoặc `Enter` để chơi, `Q` để thoát.
- Hết ván: `R` để chơi lại, `Q` để thoát.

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

## Bảng xếp hạng

- Hiển thị Top 5 người chơi có điểm số cao nhất.
- Bảng xếp hạng xuất hiện ở màn hình mở đầu và khi kết thúc ván.
- Khi đạt Top 5, người chơi có thể nhập tên (tối đa 12 ký tự) để ghi danh.

## Tài liệu

- [Thiết kế kỹ thuật](docs/technical-design.md)
- [Hướng dẫn build](docs/build.md) (MinGW, MSVC, Linux/Wine)

## Quy trình đóng góp

Các thành viên vui lòng đọc [CONTRIBUTING.md](CONTRIBUTING.md) để nắm rõ quy trình làm việc và đóng góp vào dự án.

Theo dõi công việc và tiến độ dự án tại [GitHub Projects](https://github.com/orgs/uit-ss004-g11-nhom05/projects/1).

## Thành viên và vai trò

| STT | Họ và tên | MSSV |
|---|---|---|
| 1 | Nguyễn Lâm Thanh Quý | 26730127 |
| 2 | Dương Thanh Quí | 23730041 |
| 3 | Lưu Khoa Học | 26730102 |
| 4 | Lê Thị Len | 26730110 |
| 5 | Đinh Quốc Trung | 22730100 |

**Phân công và đóng góp:** Xem chi tiết tại [báo cáo](https://www.overleaf.com/project/6b221ffc3dd6d5e7826b8096/share#2573d3fb22324add0805ad660538c616fed8edf22ab0e16f).
