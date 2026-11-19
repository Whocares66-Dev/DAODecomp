#include <windows.h>

namespace std {
class wstring {
public:
    int unk0;
    const wchar_t* ptr;      // +4: heap pointer, or inline buffer when res < 8
    int pad[3];
    unsigned int size;       // +0x14
    unsigned int res;        // +0x18
};
}

namespace Clock {
unsigned __int64 Microseconds();
}

extern void* g_services;
extern unsigned __int64 g_FileWriteBytes;
extern unsigned __int64 g_FileWriteMicroseconds;

namespace ECFileAccess {
class FileAccess {
public:
    unsigned int WriteWString(const std::wstring& s, unsigned int count);
    int unk0;
    void* handle;
};
}

// FUNCTION: 0x004C9300
unsigned int ECFileAccess::FileAccess::WriteWString(const std::wstring& s, unsigned int count)
{
    unsigned int result = 0;
    if (handle != (void*)0xffffffff) {
        unsigned __int64 start = 0;
        if (g_services != 0) {
            start = Clock::Microseconds();
        }
        DWORD written = 0;
        const wchar_t* p = (s.res >= 8) ? s.ptr : (const wchar_t*)&s.ptr;
        WriteFile(handle, p, count * 2, &written, 0);
        if (start != 0) {
            g_FileWriteMicroseconds += Clock::Microseconds() - start;
        }
        g_FileWriteBytes += written;
        result = written >> 1;
    }
    return result;
}
