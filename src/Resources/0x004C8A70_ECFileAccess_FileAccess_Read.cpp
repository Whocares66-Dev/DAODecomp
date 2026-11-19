#include <windows.h>

extern void* g_services;
extern unsigned __int64 g_FileReadBytes;
extern unsigned __int64 g_FileReadMicroseconds;

class Clock {
public:
    static unsigned __int64 Microseconds();
};

namespace ECFileAccess {
class FileAccess {
public:
    DWORD Read(void* buf, unsigned int size, unsigned int count);
    int unk0;
    void* handle;
};
}

// FUNCTION: 0x004C8A70
DWORD ECFileAccess::FileAccess::Read(void* buf, unsigned int size, unsigned int count)
{
    DWORD result = 0;
    if (handle != (void*)0xffffffff) {
        unsigned __int64 start = 0;
        if (g_services != 0) {
            start = Clock::Microseconds();
        }
        DWORD bytesRead = 0;
        ReadFile(handle, buf, size * count, &bytesRead, 0);
        if (start != 0) {
            g_FileReadMicroseconds += Clock::Microseconds() - start;
        }
        g_FileReadBytes += bytesRead;
        result = bytesRead;
    }
    return result;
}
