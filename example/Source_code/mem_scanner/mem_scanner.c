#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <tlhelp32.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Lấy danh sách địa chỉ cơ sở của tất cả các module trong tiến trình mục tiêu
DWORD GetModuleBases(DWORD pid, ULONG_PTR** bases) {
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
    if (hSnap == INVALID_HANDLE_VALUE) return 0;

    MODULEENTRY32W me;
    me.dwSize = sizeof(me);
    DWORD count = 0, cap = 16;
    *bases = (ULONG_PTR*)malloc(cap * sizeof(ULONG_PTR));

    if (Module32FirstW(hSnap, &me)) {
        do {
            if (count >= cap) {
                cap *= 2;
                *bases = (ULONG_PTR*)realloc(*bases, cap * sizeof(ULONG_PTR));
            }
            (*bases)[count++] = (ULONG_PTR)me.modBaseAddr;
        } while (Module32NextW(hSnap, &me));
    }
    CloseHandle(hSnap);
    return count;
}

// Kiểm tra xem địa chỉ có nằm trong module hợp pháp không
// (Phương pháp đơn giản: kiểm tra địa chỉ cơ sở, đủ dùng cho lab)
BOOL IsInModule(ULONG_PTR addr, ULONG_PTR* bases, DWORD count) {
    for (DWORD i = 0; i < count; i++) {
        if (addr == bases[i]) return TRUE;
    }
    return FALSE;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: %s <PID> <OutputFile>\n", argv[0]);
        return 1;
    }

    DWORD pid = (DWORD)atoi(argv[1]);
    const char* outFile = argv[2];

    // Mở tiến trình mục tiêu
    HANDLE hProc = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
    if (!hProc) {
        printf("[-] OpenProcess failed. Error code: %lu\n", GetLastError());
        return 1;
    }

    // Lấy danh sách module hợp pháp
    ULONG_PTR* moduleBases = NULL;
    DWORD moduleCount = GetModuleBases(pid, &moduleBases);
    printf("[+] Loaded %lu modules.\n", moduleCount);

    FILE* fp = fopen(outFile, "wb");
    if (!fp) {
        printf("[-] Cannot create output file.\n");
        free(moduleBases);
        CloseHandle(hProc);
        return 1;
    }

    MEMORY_BASIC_INFORMATION mbi;
    BYTE* addr = NULL;
    DWORD suspiciousCount = 0;
    SIZE_T totalDumped = 0;

    // Duyệt qua không gian địa chỉ
    while (VirtualQueryEx(hProc, addr, &mbi, sizeof(mbi))) {
        // Điều kiện phát hiện: đã commit, là bộ nhớ private, và có thể thực thi
        BOOL isCommitted = (mbi.State == MEM_COMMIT);
        BOOL isPrivate = (mbi.Type == MEM_PRIVATE);
        BOOL isExecutable = (mbi.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ |
            PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) != 0;

        if (isCommitted && isPrivate && isExecutable) {
            // Kiểm tra thêm xem có nằm trong module hợp pháp không
            if (!IsInModule((ULONG_PTR)mbi.BaseAddress, moduleBases, moduleCount)) {
                printf("[!] Suspicious: Base=0x%p, Size=0x%zX, Protect=0x%X\n",
                    mbi.BaseAddress, mbi.RegionSize, mbi.Protect);

                // Đọc nội dung bộ nhớ
                BYTE* buffer = (BYTE*)malloc(mbi.RegionSize);
                SIZE_T bytesRead = 0;
                if (ReadProcessMemory(hProc, mbi.BaseAddress, buffer, mbi.RegionSize, &bytesRead)) {
                    // Ghi vào tệp: [địa chỉ cơ sở 8 byte] + [kích thước 8 byte] + [dữ liệu]
                    fwrite(&mbi.BaseAddress, sizeof(mbi.BaseAddress), 1, fp);
                    fwrite(&bytesRead, sizeof(bytesRead), 1, fp);
                    fwrite(buffer, 1, bytesRead, fp);
                    totalDumped += bytesRead;
                    suspiciousCount++;
                }
                else {
                    printf("    [-] Read failed. Error code: %lu\n", GetLastError());
                }
                free(buffer);
            }
        }

        // Tiến tới vùng tiếp theo
        addr = (BYTE*)mbi.BaseAddress + mbi.RegionSize;
        if (addr <= (BYTE*)mbi.BaseAddress) break; // chống tràn
    }

    fclose(fp);
    free(moduleBases);
    CloseHandle(hProc);

    printf("[+] Done. Found %lu suspicious regions, dumped %zu bytes to %s\n",
        suspiciousCount, totalDumped, outFile);

    // Dừng màn hình để xem kết quả nếu chạy trực tiếp bằng double-click
    system("pause");
    return 0;
}
