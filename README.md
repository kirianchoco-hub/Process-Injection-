# Kỹ thuật Process Injection

## 1. Mục đích tài liệu
lựa chọn nghiên cứu kỹ thuật **Process Injection** trong bối cảnh nghiên cứu bảo mật và phân tích mã độc.

## 2. Lý do chính

- **Né tránh phòng thủ**: Mã độc ẩn trong tiến trình tin cậy (`explorer.exe`, `svchost.exe`), kế thừa quyền và ngụy trang hành vi, vượt qua phát hiện dựa trên tiến trình/tệp tin.
- **Kế thừa quyền hạn**: Tiêm vào tiến trình chạy quyền `SYSTEM`/admin → mã độc lập tức có đặc quyền cao hơn.
- **Thực thi không tệp (Fileless)**: Chỉ tồn tại trong bộ nhớ, không ghi đĩa → vượt qua quét chữ ký tệp tin.
- **Lạm dụng API hợp pháp**: `VirtualAllocEx`, `WriteProcessMemory`, `CreateRemoteThread`… không thể vô hiệu hóa trực tiếp, buộc phải hiểu **mẫu hành vi** để phát hiện tinh vi.
- **Tính phổ quát**: Kỹ thuật con **T1055** (MITRE ATT&CK) gồm DLL Injection, Process Hollowing, APC Injection… có trên Windows/Linux/macOS; đã thành công cụ phổ thông (Cobalt Strike), không chỉ APT.

## 3. Kết luận
Process Injection là **điểm giao thoa cốt lõi giữa tấn công và phòng thủ** — không thể bỏ qua khi nghiên cứu mã độc và bảo mật hệ thống.

## 4. Phạm vi / Hướng nghiên cứu tiếp theo

- Phân loại các kỹ thuật con (DLL Injection, Process Hollowing, APC Injection, Thread Hijacking…).
- Phân tích chuỗi gọi API bất thường để xây dựng quy tắc phát hiện.
- Đánh giá khả năng phòng thủ của hệ thống với từng kỹ thuật.
