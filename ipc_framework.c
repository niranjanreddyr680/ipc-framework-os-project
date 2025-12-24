#include <windows.h>
#include <stdio.h>
#include <string.h>

void named_pipe_ipc() {
    HANDLE hPipe;
    char buffer[128];
    DWORD bytesRead, bytesWritten;

    hPipe = CreateNamedPipe(
        "\\\\.\\pipe\\SecurePipe",
        PIPE_ACCESS_DUPLEX,
        PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
        1,
        128,
        128,
        0,
        NULL
    );

    if (hPipe == INVALID_HANDLE_VALUE) {
        printf("Pipe creation failed\n");
        return;
    }

    printf("\n[PIPE] Waiting for connection...\n");
    ConnectNamedPipe(hPipe, NULL);

    ReadFile(hPipe, buffer, sizeof(buffer), &bytesRead, NULL);
    printf("[PIPE] Received: %s\n", buffer);

    char reply[] = "Pipe access granted";
    WriteFile(hPipe, reply, sizeof(reply), &bytesWritten, NULL);

    CloseHandle(hPipe);
}

void shared_memory_ipc() {
    HANDLE hMap;
    char *data;

    hMap = CreateFileMapping(
        INVALID_HANDLE_VALUE,
        NULL,
        PAGE_READWRITE,
        0,
        256,
        "SecureSharedMemory"
    );

    data = (char *)MapViewOfFile(
        hMap,
        FILE_MAP_ALL_ACCESS,
        0,
        0,
        256
    );

    strcpy(data, "Shared Memory Data: Authorized Process");
    printf("\n[SHARED MEMORY] Data Written: %s\n", data);

    UnmapViewOfFile(data);
    CloseHandle(hMap);
}

void mailslot_ipc() {
    HANDLE hSlot, hFile;
    DWORD bytesWritten, bytesRead;
    char buffer[128];

    hSlot = CreateMailslot(
        "\\\\.\\mailslot\\SecureSlot",
        0,
        MAILSLOT_WAIT_FOREVER,
        NULL
    );

    hFile = CreateFile(
        "\\\\.\\mailslot\\SecureSlot",
        GENERIC_WRITE,
        FILE_SHARE_READ,
        NULL,
        OPEN_EXISTING,
        0,
        NULL
    );

    char msg[] = "Secure message via mailslot";
    WriteFile(hFile, msg, sizeof(msg), &bytesWritten, NULL);

    ReadFile(hSlot, buffer, sizeof(buffer), &bytesRead, NULL);
    printf("\n[MAILSLOT] Message Received: %s\n", buffer);

    CloseHandle(hFile);
    CloseHandle(hSlot);
}

int main() {
    printf("=== Comprehensive IPC Framework (Windows) ===\n");

    shared_memory_ipc();
    mailslot_ipc();
    named_pipe_ipc();

    printf("\nIPC Demonstration Completed Successfully\n");
    return 0;
}
