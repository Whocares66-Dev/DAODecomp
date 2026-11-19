#include <windows.h>

namespace ECFileAccess {
class FileAccess {
public:
    void EndDirectoryWatch();
    int unk0;
    void* handle;
    OVERLAPPED ov[2];
    void* events[2];
    void* bufs[2];
    unsigned int bufferSize;
    int index;
};
}

// FUNCTION: 0x004C8CC0
void ECFileAccess::FileAccess::EndDirectoryWatch()
{
    if (events[index] != INVALID_HANDLE_VALUE) {
        DWORD transferred = 0;
        if (WaitForSingleObject(events[index], 0) == 0) {
            GetOverlappedResult(handle, &ov[index], &transferred, 0);
        }
        CancelIo(handle);
    }
    void** p = events;
    for (int i = 2; i != 0; --i) {
        if (*p != INVALID_HANDLE_VALUE) {
            CloseHandle(*p);
            *p = INVALID_HANDLE_VALUE;
        }
        ++p;
    }
}
