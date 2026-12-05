# HƯỚNG DẪN SỬ DỤNG VÀ CẤU TRÚC MÃ NGUỒN
**Dự án:** Phân tích & Phát hiện kỹ thuật Process Injection (T1055)

---

## 1. Cấu trúc thư mục dự án

Toàn bộ mã nguồn và công cụ được tổ chức trong thư mục gốc: `E:\Malware_Analysist\`

```text
E:\Malware_Analysist\
│
├── atomics\                        # Thư mục chứa công cụ tấn công (Atomic Red Team)
│   └── T1055\bin\x64\              # Chứa CreateRemoteThread.exe (Injector)
│
├── SourceCode\                     # Chứa mã nguồn Visual Studio
│   ├── Process_Injection\          # Project chứa tiến trình mục tiêu (Target)
│   └── mem_scanner\                # Project chứa công cụ quét bộ nhớ (Scanner)
│
├── bin\                            # Chứa các file .exe sau khi build (Output)
│   └── x64\Debug\
│       ├── Process_Injection.exe   # Tiến trình mục tiêu
│       └── mem_scanner.exe         # Công cụ phát hiện
│
├── analyze.py                      # Script Python phân tích file dump
└── dump_target.bin                 # File bộ nhớ trích xuất (sinh ra khi chạy)
2. Hướng dẫn sử dụng chi tiết
Thực hiện tuần tự các bước sau trong PowerShell (quyền Administrator).

Bước 1: Build mã nguồn (Nếu chưa có file .exe)
Mở Solution trong thư mục SourceCode\ bằng Visual Studio.

Đảm bảo thanh công cụ đang chọn chế độ Debug và x64.

Nhấn Ctrl + Shift + B (Build Solution).

Kiểm tra thư mục bin\x64\Debug\ để chắc chắn 2 file .exe đã được tạo.

Bước 2: Khởi chạy Tiến trình mục tiêu
Khởi chạy chương trình nạn nhân và lấy PID:

powershell
$target = "E:\Malware_Analysist\bin\x64\Debug\Process_Injection.exe"
$p = Start-Process $target -PassThru
Write-Host "Target dang chay voi PID: $($p.Id)" -ForegroundColor Green
(Giữ nguyên cửa sổ console đen hiện ra, không tắt nó).

Bước 3: Thực hiện Tấn công (Process Injection)
Sử dụng công cụ của Atomic Red Team để tiêm shellcode vào tiến trình vừa tạo:

powershell
$injector = "E:\Malware_Analysist\atomics\T1055\bin\x64\CreateRemoteThread.exe"
& $injector -pid $p.Id -debug
(Nếu thành công, bạn sẽ thấy cửa sổ Calculator bật lên và không có lỗi Access is denied).

Bước 4: Quét và Dump bộ nhớ
Chạy công cụ mem_scanner.exe để phát hiện vùng nhớ đáng ngờ và trích xuất ra file:

powershell
$scanner = "E:\Malware_Analysist\bin\x64\Debug\mem_scanner.exe"
& $scanner $p.Id "E:\Malware_Analysist\dump_target.bin"
(Kết quả sẽ báo tìm thấy vùng nhớ PAGE_EXECUTE_READ và lưu file dump).

Bước 5: Phân tích file Dump
Sử dụng Python để đọc file dump_target.bin và tìm kiếm các chuỗi ký tự đáng ngờ (như Zhcalc, WinExec):

powershell
python "E:\Malware_Analysist\analyze.py"
Bước 6: Dọn dẹp
Sau khi phân tích xong, đóng cửa sổ Calculator, tắt cửa sổ console mục tiêu, và dọn dẹp file:

powershell
Stop-Process -Id $p.Id -Force
Remove-Item "E:\Malware_Analysist\dump_target.bin" -ErrorAction SilentlyContinue
