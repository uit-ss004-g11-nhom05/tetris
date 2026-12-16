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
| `P` | Tạm dừng / tiếp tục game |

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
- [Quy trình làm việc nhóm](docs/quy-trinh-lam-viec.md)

## Quy trình đóng góp

Các thành viên vui lòng đọc [CONTRIBUTING.md](CONTRIBUTING.md) để nắm rõ quy trình làm việc và đóng góp vào dự án.

Theo dõi công việc và tiến độ dự án tại [GitHub Projects](https://github.com/orgs/uit-ss004-g11-nhom05/projects/1).

## Thành viên và vai trò

| STT | Họ và tên | MSSV | Vai trò |
|---|---|---|---|
| 1 | Nguyễn Lâm Thanh Quý | 26730127 |  |
| 2 | Dương Thanh Quí | 23730041 |  |
| 3 | Lưu Khoa Học | 26730102 |  |
| 4 | Lê Thị Len | 26730110 |  |
| 5 | Đinh Quốc Trung | 22730100 |  |

## Quy tắc làm việc nhóm

- Quyết định chung được thông qua khi có ít nhất 4/5 thành viên đồng ý.
- Phản hồi tin nhắn quan trọng trong 12–24 giờ; báo trước ít nhất 12 tiếng nếu trễ hạn.
- Mỗi tính năng làm trên một nhánh riêng, gộp vào `main` qua Pull Request và được ít nhất 1 thành viên khác xem lại.
- Tiến độ công việc được theo dõi trên GitHub Projects; trao đổi và họp nhóm trên Slack.
- Chi tiết đầy đủ xem trong hợp đồng nhóm ở báo cáo `Nhom05.pdf`.
