### What is process injection?
- Tấn công chèn tiến trình là một kỹ thuật né tránh phòng thủ được kẻ thù sử dụng để thực thi mã tùy ý trong không gian địa chỉ của một tiến trình khác.
- Điều này cho phép phần mềm độc hại che giấu hành động của nó, mượn quyền hạn của tiến trình mục tiêu và né tránh các công cụ giám sát an ninh tập trung vào chương trình độc hại ban đầu
- Đây là một thành phần cơ bản của nhiều cuộc tấn công không cần tệp và tấn công trong bộ nhớ
- Đặc điểm:
  + Thực thi lén lút: Chạy các phần mềm độc hại dưới vỏ bọc các tiến trình hệ thống hợp pháp như explore.exe hoặc svchost.exe để tránh bị phát hiện
  + Tấn công leo thang đặc quyền: Kế thừa các mã thông báo truy cập và quyền hạn của tiến trình máy chủ, thường cấp cho kẻ tấn công các đặc quyền hệ thống cao hơn
  + Sự hiện diện dễ thay đổi: Hoạt động chủ yếu trong bộ nhớ, khiến các công cụ phân tích pháp y và chống virus truyền thống dựa trên ổ đĩa khó xác định được mối đe dọa
  + Bản chất khó nắm bắt: Vượt qua các cơ chế kiểm soát bảo mật dựa trên danh sách trắng ứng dụng và quy trình bằng cách chiếm quyền điều khiển các luồng quy trình hiện có, đáng tin cậy
  + Triển khai phức tạp: Sử dụng API cấp thấp của Windows như VirtualAllocEx và WriteProcessMemory để thao tác các phân đoạn bộ nhớ của tiến trình từ xa

### Giải thích kỹ thuật thực hiện
- Tấn công chèn mã độc vào tiến trình là một kỹ thuật tấn công mạng trong đó kẻ tấn công chuyển mã hoặc toàn bộ tải trọng từ một tiến trình độc hại ( tiến trình chèn) vào một tiến trình lành tính, đang chạy (tiến trình mục tiêu).
- Mục tiêu là làm tổn hại luồng điều khiển của tiến trình mục tiêu, buộc nó phải thực thi mã ẩn của kẻ tấn công
- Gồm 3 bước cơ bản:
  + Phân bổ: Quá trình tiêm sử dụng các API của Windows, chẳng hạn như VirtualAllocEx, để dành riêng không gian bộ nhớ trong tiến trình mục tiêu
  + Ghi dữ liệu: Mã độc hại (thường là shellcode hoặc DLL) được ghi vào vùng nhớ mới được cấp phát này bằng các hàm như WriteProcessMemory
  + Thực thi: Cuối cùng, công cụ tiêm mã độc buộc tiến trình mục tiêu phải thực thi mã độc. Điều này thường được thực hiện bằng cách tạo một luồng từ xa mới bằng hàm CreateRemoteThread hoặc chiếm quyền điều khiển luồng thực thi hiện có

### Quy trình tiêm từng bước
##### Bước 1: Khám phá và kết nối với mục tiêu
- Xác định mục tiêu : Công cụ tiêm mã độc sử dụng các hàm như CreateToolhelp32Snapshot hoặc các API Windows khác để liệt kê tất cả các tiến trình đang chạy trên hệ thống và xác định mục tiêu phù hợp. Các mục tiêu thường được chọn dựa trên mức độ tin cậy cao của chúng hoặc quyền truy cập của chúng
- Thu thập xử lý : Sau khi xác định được đối tượng cần tiêm, tác nhân sẽ gọi một hàm như OpenProcess . Điều này rất quan trọng để có được một xử lý tiến trình với đủ quyền hạn—cụ thể là đọc, ghi và tạo luồng—để thực hiện các thao tác tiếp theo trong không gian bộ nhớ của mục tiêu. Xử lý này đóng vai trò là kênh liên lạc giữa hai tiến trình khác nhau.
##### Bước 2: Phân bổ bộ nhớ từ xa
- Đặt chỗ không gian ảo : Bộ tiêm gọi VirtualAllocEx, một hàm chuyên dụng để phân bổ hoặc đặt trước một vùng trang trong không gian địa chỉ ảo của tiến trình mục tiêu từ xa.
- Thiết lập quyền : Điều quan trọng là, công cụ tiêm mã độc thiết lập các cờ bảo vệ bộ nhớ cho vùng mới này bao gồm PAGE_EXECUTE_READWRITE . Điều này cho phép bộ nhớ lưu trữ dữ liệu, được đọc và quan trọng nhất là được thực thi như mã lệnh sau khi mã độc được đưa vào.
##### Bước 3: Chuyển giao dữ liệu
- Truyền dữ liệu : Hàm WriteProcessMemory được gọi. Nguồn là payload của kẻ tấn công (thường là một bộ đệm shellcode thô hoặc đường dẫn DLL) nằm trong bộ nhớ của bộ phận tiêm mã, và đích là địa chỉ bắt đầu của vùng được cấp phát mới trong không gian địa chỉ của mục tiêu.
- Kiểm tra tính toàn vẹn dữ liệu : Mặc dù không phải lúc nào cũng được nêu rõ, mục tiêu là đảm bảo dữ liệu được sao chép từng byte một, sẵn sàng cho việc thực thi.
##### Bước 4: Thực thi mã từ xa
- Tạo luồng : Phương pháp đơn giản nhất là sử dụng CreateRemoteThread . Lệnh này hướng dẫn hệ điều hành tạo một luồng thực thi mới, độc lập trong tiến trình mục tiêu, với điểm bắt đầu thực thi được thiết lập rõ ràng tại địa chỉ bộ nhớ nơi chứa payload được tiêm vào.
- Tấn công chiếm quyền điều khiển luồng : Các kỹ thuật nâng cao hơn có thể sử dụng các cuộc gọi thủ tục bất đồng bộ (APC) hoặc chiếm quyền điều khiển luồng . Trong những trường hợp này, kẻ tấn công tránh tạo một luồng mới và thay vào đó tạm thời dừng một luồng hiện có trong tiến trình của nạn nhân, sửa đổi con trỏ lệnh (thanh ghi RIP/EIP) để trỏ đến mã được chèn vào, và sau đó tiếp tục luồng. Luồng hợp pháp do đó bị "chiếm quyền điều khiển" để thực thi phần mềm độc hại, khiến hoạt động phát sinh khó truy vết ngược lại việc tạo ra một luồng đáng ngờ.
- 
