# Quy trình làm việc nhóm – Nhóm 05

Tài liệu mô tả cách nhóm tổ chức công việc trong suốt đồ án. Quy ước kỹ thuật chi tiết (đặt tên branch, commit, PR, xử lý conflict) xem tại [CONTRIBUTING.md](../CONTRIBUTING.md).

## 1. Công cụ

| Công cụ | Dùng để |
|---|---|
| GitHub Projects | Chia việc và theo dõi tiến độ theo cột Todo → In Progress → In Review → Done |
| GitHub (Git) | Lưu code, mỗi việc một branch, gộp vào `main` qua Pull Request |
| Slack | Kênh học phần: họp nhóm, trao đổi, hỏi giảng viên |
| Overleaf | Soạn báo cáo bằng LaTeX và xuất file `Nhom05.pdf` |

## 2. Chia việc

- Mỗi công việc là một issue, tạo bằng template (Tính năng, Lỗi, Công việc).
- Issue được gắn nhãn theo mảng: `area: gameplay` (code game), `area: report` (báo cáo), `area: process` (nộp bài, vấn đáp); thêm `bonus` cho tính năng cộng điểm.
- Issue được gom theo mốc (milestone) theo tuần, mốc cuối là **Nộp bài & vấn đáp**.
- Người nhận việc tự gán tên mình vào issue và kéo thẻ sang **In Progress**.

## 3. Từ lúc nhận việc đến lúc hoàn thành

1. Nhận issue trên GitHub Projects.
2. Tạo branch riêng từ `main` mới nhất.
3. Commit nhỏ, mỗi commit một ý.
4. Mở Pull Request, điền template, kéo thẻ sang **In Review**.
5. Ít nhất 1 thành viên khác xem lại và duyệt (Approve).
6. Merge vào `main`; issue tự đóng và sang **Done**.

## 4. Họp và liên lạc

- Họp nhóm mỗi tối trên Slack, mỗi người báo: hôm qua làm gì, hôm nay làm gì, đang vướng gì.
- Tin nhắn quan trọng phản hồi trong 12–24 giờ; trễ hạn phải báo trước ít nhất 12 tiếng.
- Quyết định chung cần ít nhất 4/5 thành viên đồng ý.

## 5. Đánh giá đóng góp

Mức đóng góp của từng thành viên được đánh giá theo tiêu chí trong hợp đồng nhóm, dựa trên lịch sử thực tế: issue trên GitHub Projects, commit và Pull Request trên GitHub, tham gia họp trên Slack.