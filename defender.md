# Chiến lược phòng thủ và giảm thiểu rủi ro
### Nguyên tắc đặc quyền tối thiểu (PoLP) :
- Hành động : Hạn chế quyền truy cập của tài khoản người dùng và ứng dụng ở mức tối thiểu cần thiết cho chức năng của chúng.
- Lợi ích : Ngăn chặn phần mềm độc hại có quyền hạn thấp giành được quyền PROCESS_CREATE_THREAD hoặc PROCESS_VM_WRITE cần thiết để chèn mã vào các tiến trình hệ thống có tính toàn vẹn cao.
### Chính sách toàn vẹn mã (ví dụ: Kiểm soát ứng dụng Windows Defender - WDAC):
- Hành động : Triển khai các chính sách hạn chế việc chạy các tệp thực thi và tập lệnh dựa trên chứng chỉ của nhà cung cấp hoặc mã băm của tệp.
- Lợi ích : Ngăn chặn trực tiếp việc thực thi đoạn mã độc hại ban đầu (phần mềm tiêm mã) và thường có thể chặn việc tải các DLL không có chữ ký được sử dụng trong quá trình tiêm mã.
### Bảo vệ chống khai thác lỗ hổng / Bảo vệ bộ nhớ:
- Hành động : Kích hoạt và cấu hình các tính năng như Control Flow Guard (CFG) và Data Execution Prevention (DEP) ở cấp độ hệ điều hành.
- Lợi ích : Làm cho kẻ tấn công khó chiếm quyền điều khiển luồng hoặc thực thi mã từ các phân đoạn bộ nhớ không thể thực thi hơn đáng kể, làm gián đoạn các kỹ thuật nâng cao như chiếm quyền điều khiển luồng (Thread Hijacking).
### Giám sát và chặn quy trình: EDR / XDR
- Hành động : Cấu hình các công cụ EDR nâng cao để chặn các cuộc gọi API liên tiến trình có rủi ro cao cụ thể (ví dụ: chặn CreateRemoteThread bắt nguồn từ các tiến trình có độ tin cậy thấp cụ thể).
- Lợi ích : Ngăn chặn trực tiếp bước thực thi cuối cùng, quan trọng của nhiều cuộc tấn công chèn mã độc.
### Tạo quy trình bảo mật:
- Hành động : Tận dụng các tính năng hiện đại của hệ điều hành giúp tăng cường kiểm soát an ninh xung quanh việc tạo tiến trình, chẳng hạn như kiểm tra chữ ký bắt buộc đối với các tệp thực thi.
- Lợi ích : Giảm số lượng mục tiêu hợp pháp tiềm năng có thể được sử dụng cho các kỹ thuật như Process Hollowing và Process Doppelgänging.
