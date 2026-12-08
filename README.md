# Tetris – Nhóm 05

Đồ án cuối kỳ môn **Kỹ năng nghề nghiệp** (SS004.G11.CN1.CNTT, UIT – CITD).

## Chạy game

Code dùng `conio.h`, `system("cls")` và `_sleep`, nên build trên Windows (Dev-C++, Code::Blocks hoặc MinGW):

```bash
g++ tetris.cpp -o tetris.exe
./tetris.exe
```

Phím: `a` trái, `d` phải, `x` rơi nhanh, `q` thoát.

## Quy trình làm việc

1. Mỗi việc một branch tách từ `main`, đặt tên `<loại>/<số issue>-<mô-tả-ngắn>` (vd. `feature/remove-line`).
2. Commit nhỏ, message rõ ràng; ai làm phần nào thì tự commit phần đó.
3. Mở Pull Request vào `main`, cần ít nhất 1 người duyệt rồi mới merge.
4. `main` được bảo vệ: không push thẳng, không force push.

Chi tiết xem [CONTRIBUTING.md](CONTRIBUTING.md). Quản lý công việc trên [GitHub Projects](https://github.com/orgs/uit-ss004-g11-nhom05/projects/1).

## Phân công tuần 2 (gợi ý của giảng viên)

| Việc | Branch gợi ý |
|---|---|
| Viết hàm `removeLine()` | `feature/remove-line` |
| Vẽ lại viền và block cho vuông vức | `feature/square-ui` |
| Xoay block | `feature/rotate` |
| Tăng tốc độ rơi sau mỗi lần xoá dòng | `feature/speed-up` |
