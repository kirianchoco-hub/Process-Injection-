# Báo Cáo Phân Tích Mô Phỏng Process Injection & Memory Scanning

## 1. Kẻ tấn công (Công cụ Atomic Red Team)

**"Kẻ đột nhập"** chính là `CreateRemoteThread.exe` – một công cụ mô phỏng tấn công đến từ bộ **Atomic Red Team**. Thay vì mở Calculator theo cách thông thường, nó chọn cách "bám nhờ" vào một tiến trình hợp pháp vô tội.

* **Nạn nhân:** Tiến trình `Process_Injection.exe` (**PID 8416**) – một chương trình console cơ bản chỉ chạy vòng lặp vô hạn và in dữ liệu ra màn hình, hoàn toàn không có lớp bảo vệ nào.
* **Chiêu trò (Chuỗi 6 bước API kinh điển):**
  1. `OpenProcess`: Mở khóa và lấy quyền truy cập vào tiến trình nạn nhân.
  2. `VirtualAllocEx`: Xin cấp phát một vùng bộ nhớ mới bên trong tiến trình nạn nhân.
  3. `WriteProcessMemory`: Ghi đoạn mã độc (shellcode) vào vùng nhớ vừa cấp phát.
  4. `VirtualProtectEx`: Thay đổi quyền truy cập vùng nhớ để cho phép thực thi mã.
  5. `CreateRemoteThread`: Tạo luồng từ xa, ra lệnh cho tiến trình nạn nhân tự thực thi đoạn mã độc đó.
* **Hậu quả:** Đoạn shellcode "đội lốt" đã gọi hàm `WinExec` để khởi chạy **Calculator (`calc.exe`)**. Cửa sổ máy tính xuất hiện chính là bằng chứng cho thấy mã độc đã thực thi thành công dưới danh nghĩa của tiến trình hợp pháp. Trong kịch bản thực tế, điều này có thể dẫn đến những hậu quả nghiêm trọng.

---

## 2. Hệ thống phòng thủ (Công cụ `mem_scanner`)

Đây là lúc "thám tử" `mem_scanner.exe` vào cuộc. Nhiệm vụ của nó là quét toàn bộ không gian bộ nhớ của **PID 8416** thông qua API `VirtualQueryEx` để tìm ra các vùng nhớ bất thường.

* **Manh mối (3 đặc điểm nhận diện):**
  1. Là bộ nhớ riêng tư (`MEM_PRIVATE`) – không được ánh xạ từ file hệ thống trên ổ đĩa.
  2. Có quyền thực thi (`PAGE_EXECUTE_READ`) – cho phép CPU chạy mã lệnh trực tiếp tại đây.
  3. **"Không có giấy tờ tùy thân"** – không liên kết với bất kỳ module `.exe` hay `.dll` hợp pháp nào.
* **Tang vật:** Công cụ phát hiện một vùng nhớ khả nghi tại địa chỉ:
  * **Base Address:** `0x1CC31E60000`
  * **Size:** `0x1000` (4KB)
  * **Protection:** `0x20` (`PAGE_EXECUTE_READ`)
  > Đây chính là nơi ẩn náu của đoạn shellcode.
* **Thu giữ:** Ngay lập tức, `mem_scanner` tiến hành trích xuất (dump) toàn bộ nội dung vùng nhớ này ra tệp `dump_target.bin` để phục vụ điều tra.

---

## 3. Phân tích chứng cứ (Script Python)

Bước cuối cùng là phân tích tệp nhị phân `dump_target.bin` bằng Python để xác minh bản chất của vùng nhớ bị thu giữ.

* **Dấu vết phát hiện:** Các chuỗi ký tự ASCII lộ thiên như `Zhcalc` và `WinEu` (một phần của chuỗi hàm `WinExec`) xuất hiện rõ ràng trong dữ liệu nhị phân.
* **Kết luận:** Vùng nhớ mà `mem_scanner` phát hiện không phải là dữ liệu rác ngẫu nhiên, mà chính là một đoạn **shellcode** được thiết kế chuyên biệt để gọi lệnh mở Calculator. Quá trình điều tra hoàn tất!
