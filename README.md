<h1 align="center">Tetris game – Nhóm 05</h1>

Đồ án cuối kỳ môn **Kỹ năng nghề nghiệp** (SS004.G11.CN1.CNTT), Trường Đại học Công nghệ Thông tin – ĐHQG TP.HCM (UIT).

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

## Thành viên và vai trò

| STT | Họ và tên | MSSV | Vai trò |
|---|---|---|---|
| 1 | Nguyễn Lâm Thanh Quý | 26730127 | Trưởng nhóm: điều phối, quản lý GitHub Projects, review code, tổng hợp và nộp bài |
| 2 | Dương Thanh Quý | 23730041 | Lập trình chính phần lõi game |
| 3 | Lưu Khoa Học | 26730102 | Lập trình chính phần lõi game, quản lý kho Git |
| 4 | Lê Thị Len | 26730110 | Lập trình tính năng phụ (âm thanh), trình bày LaTeX trên Overleaf |
| 5 | Đinh Quốc Trung | 22730100 | Lập trình tính năng phụ (High Score), soạn hợp đồng nhóm |

## Quy tắc làm việc nhóm

- Quyết định chung được thông qua khi có ít nhất 4/5 thành viên đồng ý.
- Phản hồi tin nhắn quan trọng trong 12–24 giờ; báo trước ít nhất 12 tiếng nếu trễ hạn.
- Mỗi tính năng làm trên một nhánh riêng, gộp vào `main` qua Pull Request và được ít nhất 1 thành viên khác xem lại.
- Tiến độ công việc được theo dõi trên GitHub Projects; trao đổi và họp nhóm trên Slack.
- Chi tiết đầy đủ xem trong hợp đồng nhóm ở báo cáo `Nhom05.pdf`.
