# Quy ước làm việc – Nhóm 05

## 1. Nhận việc
1. Vào [GitHub Projects](https://github.com/orgs/uit-ss004-g11-nhom05/projects/1), chọn issue ở cột **Todo**.
2. Tự gán mình (Assignees) và kéo sang **In Progress**.
3. Việc mới phát sinh thì tạo issue bằng template (Tính năng, Lỗi, Công việc) trước khi làm.

## 2. Branch
- Luôn tách từ `main` mới nhất: `git switch main && git pull && git switch -c <branch>`
- Đặt tên: `<loại>/<số issue>-<mô-tả-ngắn>`, ví dụ `feature/9-remove-line`, `fix/13-random-block`, `docs/23-tech-report`
- Loại: `feature`, `fix`, `refactor`, `docs`, `chore`
- **Không xoá branch sau khi merge** (chỉ tiêu hơn 6 branch).

## 3. Commit
Theo [Conventional Commits](https://www.conventionalcommits.org/), viết ngắn gọn, mỗi commit một ý:

```
feat(gameplay): add removeLine to clear full rows
fix(ui): keep top border when spawning I block
docs(readme): add rotate key
```

Kiểm tra `git config user.email` trùng email gắn với GitHub, nếu không commit sẽ không được tính cho mình.

## 4. Pull Request
1. Push branch và mở PR vào `main`, điền template, có dòng `Closes #<số issue>`.
2. Kéo issue sang **In Review**.
3. Cần **ít nhất 1 người duyệt** mới merge được (`main` đã bật bảo vệ, không push thẳng, không force push).
4. Merge bằng **Create a merge commit** (repo đã tắt squash để giữ đủ commit).

## 5. Conflict
Chỉ tiêu: hơn 3 conflict được giải quyết.
1. `git switch <branch> && git merge main`
2. Sửa các đoạn `<<<<<<<` / `>>>>>>>`, build lại và chơi thử.
3. Commit với message `merge: resolve conflict with main in <file>`.
4. Ghi vào mục **Conflict** của PR: file nào, xung đột với ai, đã giữ phần nào. Đây là minh chứng khi vấn đáp.

## 6. Hoàn thành (Definition of Done)
- Tiêu chí trong issue đã tick hết
- Build và chơi được từ `main`
- PR đã merge, issue tự đóng và sang **Done**
