#include <windows.h>

namespace Clock {
unsigned __int64 Microseconds();
}

extern void* g_services;
extern unsigned __int64 g_FileWriteBytes;
extern unsigned __int64 g_FileWriteMicroseconds;

namespace ECFileAccess {
class FileAccess {
public:
    unsigned int Write(void* buffer, unsigned int elementSize, unsigned int count);
    int unk0;
    void* handle;
};
}

// FUNCTION: 0x004C8AF0
unsigned int ECFileAccess::FileAccess::Write(void* buffer, unsigned int elementSize, unsigned int count)
{
    unsigned int result = 0;
    if (handle != (void*)0xffffffff) {
        unsigned __int64 start = 0;
        if (g_services != 0) {
            start = Clock::Microseconds();
        }
        unsigned int written = 0;
        WriteFile(handle, buffer, elementSize * count, (LPDWORD)&written, 0);
        if (start != 0) {
            g_FileWriteMicroseconds += Clock::Microseconds() - start;
        }
        g_FileWriteBytes += written;
        result = written;
    }
    return result;
}
