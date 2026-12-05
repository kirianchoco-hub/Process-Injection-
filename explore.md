# Kỹ thuật tiêm và né tránh quy trình nâng cao
### Làm rỗng quy trình (process hollowing)
- Tấn công Process Hollowing là một kỹ thuật nâng cao cơ bản tập trung vào việc chạy mã độc hại bên trong một tiến trình mới được tạo ra như hợp pháp
- Nó là sự thay thế hoàn toàn mã thực thi bên trong của một tiến trình lành tính
- Cơ chế:
  1. Kẻ tấn công tạo ra một phiên bản mới của một tệp thực thi hợp pháp, vô hại (như svchost.exe hoặc explorer.exe ) ở trạng thái tạm dừng
  2. Đoạn mã độc hại sau đó sẽ "làm rỗng" tiến trình mục tiêu bằng cách hủy ánh xạ hoặc ghi đè lên phần mã hợp pháp của nó trong bộ nhớ
  3. Kẻ tấn công cấp phát bộ nhớ mới và ghi phần mềm độc hại của chúng (thường là một tập tin PE hoàn chỉnh) vào không gian đã được tạo sẵn.
  4. Điểm vào của luồng bị tạm dừng được thay đổi để trỏ đến vị trí bắt đầu của đoạn mã độc hại được chèn vào.
  5. Sau đó, luồng xử lý được tiếp tục, khiến tiến trình trông có vẻ hợp pháp thực thi mã độc hại.
- Vì phần mềm độc hại này chạy từ một tiến trình có đường dẫn tệp, đối số dòng lệnh và tệp gốc chính xác của một chương trình hợp pháp, nên nó dễ dàng vượt qua được các bước kiểm tra danh sách trắng và tên hình ảnh đơn giản

### Tấn công chiếm đoạt ngữ cảnh luồng (thread context hijacking) 
- Cơ chế:
  1. Kẻ tấn công nhắm mục tiêu vào một luồng đang chạy hiện có trong tiến trình của nạn nhân.
  2. Luồng mục tiêu được tạm dừng bằng cách sử dụng API SuspendThread
  3. Kẻ tấn công sử dụng GetThreadContext để đọc trạng thái hiện tại của luồng, bao gồm cả các thanh ghi của nó.
  4. Kẻ tấn công sửa đổi thanh ghi Con trỏ Lệnh (EIP/RIP) trong ngữ cảnh của luồng để trỏ đến địa chỉ của mã shellcode được chèn vào.
  5. Kẻ tấn công sử dụng SetThreadContext để áp dụng ngữ cảnh đã được sửa đổi
  6. Luồng được tiếp tục bằng cách sử dụng ResumeThread . Luồng lúc này bắt đầu thực thi mã độc hại từ điểm khởi đầu mới.
- Kỹ thuật này không để lại dấu vết nào về việc tạo luồng đáng ngờ, gây khó khăn cho các hệ thống EDR giám sát hoạt động luồng. Đường dẫn thực thi chỉ đơn giản được chuyển hướng trong một luồng vốn đã chạy hợp pháp
### Quá trình Herpaderping
- Tấn công Herpaderping là một thủ đoạn ở cấp độ hệ thống tập tin, cho phép phần mềm độc hại thực thi dưới vỏ bọc của một tập tin này trong khi bằng chứng pháp y lại chỉ ra một tập tin hoàn toàn khác vô hại
- Cơ chế:
  1. Kẻ tấn công tạo ra một tập tin hợp pháp, vô hại trên ổ đĩa (Tập tin A).
  2. Kẻ tấn công mở Tệp A để ánh xạ, nhưng không đóng tay cầm
  3. Kẻ tấn công ghi đè nội dung của Tệp A trên ổ đĩa bằng phần mềm độc hại (Tệp B). Vì con trỏ tệp vẫn mở đến nội dung gốc, hệ điều hành cho rằng tệp gốc lành tính vẫn còn đó.
  4. Quá trình độc hại được khởi chạy bằng cách sử dụng con trỏ trỏ đến Tệp A gốc, lành tính. Quá trình này được nạp vào bộ nhớ dựa trên nội dung lành tính của tệp.
  5. Sau đó, kẻ tấn công khởi chạy tiến trình mới, được nạp sẵn mã độc hại
  6. Cuối cùng, kẻ tấn công đóng tay cầm tập tin và nhanh chóng sửa đổi tập tin trên ổ đĩa để nó trở lại trạng thái vô hại.
- Khi một chuyên gia phân tích bảo mật hoặc công cụ pháp y kiểm tra tiến trình đang chạy, tệp được sao lưu trên đĩa mà nó ánh xạ tới (bằng chứng pháp y) là tệp lành tính (Tệp A), trong khi đoạn mã thực sự được thực thi trong khoảng thời gian ngắn đó là tải trọng độc hại (Tệp B).

### Quá trình nhân đôi
- Process Doppelgänging là một kỹ thuật thao tác cấp độ ổ đĩa khác, tận dụng Hệ thống Tệp Giao dịch NTFS (NTFS-TxF) để chèn và thực thi mã mà không cần ghi tệp độc hại vào ổ đĩa một cách vĩnh viễn và có thể phát hiện được.
- Cơ chế:
  1. Kẻ tấn công tạo ra một giao dịch tập tin bằng NTFS-TxF. Giao dịch này giống như một môi trường biệt lập tạm thời cho các thao tác tập tin
  2. Trong giao dịch này, kẻ tấn công ghi mã độc vào một tệp tạm thời.
  3. Kẻ tấn công sử dụng tập tin từ bên trong giao dịch để tạo ảnh tiến trình. Trình tải Windows ánh xạ tập tin độc hại vào bộ nhớ trực tiếp từ không gian giao dịch.
  4. Quá trình được thực hiện
  5. Kẻ tấn công sẽ hoàn tác giao dịch (hủy bỏ nó), điều này đảm bảo rằng tệp độc hại sẽ bị xóa và không bao giờ được ghi vĩnh viễn vào bảng tệp chính (MFT) của đĩa.
- Vì tập tin thực thi độc hại chỉ tồn tại tạm thời trong ngữ cảnh giao dịch và không bao giờ được ghi vào đĩa theo cách không liên quan đến giao dịch, nên các phương pháp giám sát dựa trên tập tin truyền thống (ví dụ: quét virus) sẽ không bao giờ phát hiện ra nó, khiến nó trở thành một kỹ thuật thực thi không cần tập tin mạnh mẽ.
