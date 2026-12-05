#include <windows.h>
#include <stdio.h>

int main() {
    printf("Target process running. PID: %lu\n", GetCurrentProcessId());
    printf("Press Ctrl+C to exit.\n");
    while (1) {
        Sleep(1000);
    }
    return 0;
}