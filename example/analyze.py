import struct

file_path = r"E:\Malware_Analysist\dump_target.bin"

with open(file_path, "rb") as f:
    data = f.read()

# Đọc header do mem_scanner tạo ra (8 byte địa chỉ + 8 byte kích thước)
base_addr = struct.unpack("<Q", data[0:8])[0]
size = struct.unpack("<Q", data[8:16])[0]
shellcode = data[16:]

print(f"[*] Vùng nhớ: Base=0x{base_addr:X}, Size={size} bytes")
print(f"[*] 32 byte đầu tiên (Hex): {shellcode[:32].hex()}")

# Tìm kiếm các đặc trưng của shellcode
if b"\xfc\x48\x83\xe4" in shellcode:
    print("[!] Phát hiện prologue shellcode chuẩn của Metasploit/Windows (FC 48 83 E4).")
elif b"\x50\x51\x52\x53" in shellcode:
    print("[!] Phát hiện chuỗi lệnh push registers (thường thấy trong shellcode).")
    
# In một phần dữ liệu dạng text (nếu có)
print("\n[*] Trích xuất một số chuỗi ký tự có thể đọc được:")
import re
strings = re.findall(rb'[ -~]{4,}', shellcode)
for s in strings[:10]: # In 10 chuỗi đầu tiên
    print(f"  - {s.decode('ascii')}")