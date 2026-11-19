#include <windows.h>

namespace ECFileAccess {
class FileAccess {
public:
    bool BeginDirectoryWatch(unsigned int bufferSize);
    void* PollDirectoryChanges(unsigned int* sizeInOut);
    int unk0;
    void* handle;
    OVERLAPPED ov[2];
    void* events[2];
    void* bufs[2];
    unsigned int bufferSize;
    int index;
};
}

// FUNCTION: 0x004C8C40
void* ECFileAccess::FileAccess::PollDirectoryChanges(unsigned int* sizeInOut)
{
    int idx = index;
    void* result = 0;
    DWORD n = 0;
    if (WaitForSingleObject(events[idx], 0) == 0) {
        index = (index == 0);
        if (BeginDirectoryWatch(*sizeInOut)) {
            if (GetOverlappedResult(handle, &ov[idx], &n, 0) != 0) {
                *sizeInOut = n;
                result = bufs[idx];
            }
        }
        ResetEvent(events[idx]);
    }
    return result;
}
