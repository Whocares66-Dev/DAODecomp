#include "ECFileAccess/FileAccess.h"
#include "ECBase/ECString.h"

class EngineServices;
extern EngineServices *g_services;

unsigned __int64 g_FileReadBytes;

unsigned __int64 g_FileReadMicroseconds;

namespace Clock
{
unsigned __int64 Microseconds();
}

unsigned __int64 g_FileWriteBytes;

unsigned __int64 g_FileWriteMicroseconds;

using ECFileAccess::FileAccess;

namespace ECFileAccess
{
bool CreateDirectory(const ECBase::ECString &path, bool recursive);
}

// From src/Resources/0x004C89D0_ECFileAccess_FileAccess_Tell.cpp
// FUNCTION: 0x004C89D0
unsigned int ECFileAccess::FileAccess::Tell()
{
    void *h = handle;
    unsigned int r = 0xffffffff;
    if (h != (void *)0xffffffff)
    {
        r = SetFilePointer(h, 0, 0, 1);
    }
    return r;
}

// From src/Resources/0x004C89F0_ECFileAccess_FileAccess_Seek.cpp
// FUNCTION: 0x004C89F0
unsigned long ECFileAccess::FileAccess::Seek(unsigned char origin, long distance, long distanceHigh)
{
    HANDLE hFile = (HANDLE)handle;
    DWORD result = 0xffffffff;
    if (hFile != INVALID_HANDLE_VALUE)
    {
        LONG dist[2];
        dist[0] = distance;
        dist[1] = distanceHigh;
        result = SetFilePointer(hFile, dist[0], &dist[1], origin);
    }
    return result;
}

// From src/Resources/0x004C8A30_ECFileAccess_FileAccess_Size.cpp
// FUNCTION: 0x004C8A30
unsigned int ECFileAccess::FileAccess::Size()
{
    HANDLE hFile = handle;
    unsigned int result = 0xffffffff;
    if (hFile != (HANDLE)0xffffffff)
    {
        result = GetFileSize(hFile, 0);
    }
    return result;
}

// From src/Resources/0x004C8A50_ECFileAccess_FileAccess_Truncate.cpp
// FUNCTION: 0x004C8A50
int ECFileAccess::FileAccess::Truncate()
{
    DWORD result = 0xffffffff;
    HANDLE hFile = (HANDLE)handle;
    if (hFile != INVALID_HANDLE_VALUE)
    {
        result = SetEndOfFile(hFile);
    }
    return result;
}

// From src/Resources/0x004C8A70_ECFileAccess_FileAccess_Read.cpp
// FUNCTION: 0x004C8A70
DWORD ECFileAccess::FileAccess::Read(void *buf, unsigned int size, unsigned int count)
{
    DWORD result = 0;
    if (handle != (void *)0xffffffff)
    {
        unsigned __int64 start = 0;
        if (g_services != 0)
        {
            start = Clock::Microseconds();
        }
        DWORD bytesRead = 0;
        ReadFile(handle, buf, size * count, &bytesRead, 0);
        if (start != 0)
        {
            g_FileReadMicroseconds += Clock::Microseconds() - start;
        }
        g_FileReadBytes += bytesRead;
        result = bytesRead;
    }
    return result;
}

// From src/Resources/0x004C8AF0_ECFileAccess_FileAccess_Write.cpp
// FUNCTION: 0x004C8AF0
unsigned int ECFileAccess::FileAccess::Write(void *buffer, unsigned int elementSize, unsigned int count)
{
    unsigned int result = 0;
    if (handle != (void *)0xffffffff)
    {
        unsigned __int64 start = 0;
        if (g_services != 0)
        {
            start = Clock::Microseconds();
        }
        unsigned int written = 0;
        WriteFile(handle, buffer, elementSize * count, (LPDWORD)&written, 0);
        if (start != 0)
        {
            g_FileWriteMicroseconds += Clock::Microseconds() - start;
        }
        g_FileWriteBytes += written;
        result = written;
    }
    return result;
}

// From src/Resources/0x004C8B70_ECFileAccess_FileAccess_WriteUtf16Bom.cpp
// FUNCTION: 0x004C8B70
bool ECFileAccess::FileAccess::WriteUtf16Bom()
{
    int bom = 0xfeff;
    if (handle != (void *)0xffffffff)
    {
        if (Tell() == 0)
        {
            if (Write(&bom, 2, 1) == 2)
            {
                return true;
            }
        }
    }
    return false;
}

// From src/Resources/0x004C8BB0_ECFileAccess_FileAccess_Flush.cpp
// FUNCTION: 0x004C8BB0
bool FileAccess::Flush()
{
    bool result = false;
    HANDLE hFile = (HANDLE)handle;
    if (hFile != (HANDLE)0xffffffff)
    {
        BOOL ok = FlushFileBuffers(hFile);
        if (ok != 0)
        {
            result = true;
        }
    }
    return result;
}

// From src/Resources/0x004C8BD0_ECFileAccess_FileAccess_BeginDirectoryWatch.cpp
// FUNCTION: 0x004C8BD0
bool ECFileAccess::FileAccess::BeginDirectoryWatch(unsigned int bufferSize)
{
    bool result = false;
    if (bufs[0] == 0)
    {
        this->bufferSize = bufferSize;
        bufs[0] = ::operator new(bufferSize);
    }
    if (bufs[1] == 0)
    {
        bufs[1] = ::operator new(this->bufferSize);
    }
    int idx = index;
    BOOL ok = ReadDirectoryChangesW(handle, bufs[idx], this->bufferSize, 0, 0x1b, 0, &ov[idx], 0);
    if (ok)
        result = true;
    return result;
}

// From
// src/Resources/0x004C8C40_ECFileAccess_FileAccess_PollDirectoryChanges.cpp
// FUNCTION: 0x004C8C40
void *ECFileAccess::FileAccess::PollDirectoryChanges(unsigned int *sizeInOut)
{
    int idx = index;
    void *result = 0;
    DWORD n = 0;
    if (WaitForSingleObject(events[idx], 0) == 0)
    {
        index = (index == 0);
        if (BeginDirectoryWatch(*sizeInOut))
        {
            if (GetOverlappedResult(handle, &ov[idx], &n, 0) != 0)
            {
                *sizeInOut = n;
                result = bufs[idx];
            }
        }
        ResetEvent(events[idx]);
    }
    return result;
}

// From src/Resources/0x004C8CC0_ECFileAccess_FileAccess_EndDirectoryWatch.cpp
// FUNCTION: 0x004C8CC0
void ECFileAccess::FileAccess::EndDirectoryWatch()
{
    if (events[index] != INVALID_HANDLE_VALUE)
    {
        DWORD transferred = 0;
        if (WaitForSingleObject(events[index], 0) == 0)
        {
            GetOverlappedResult(handle, &ov[index], &transferred, 0);
        }
        CancelIo(handle);
    }
    void **p = events;
    for (int i = 2; i != 0; --i)
    {
        if (*p != INVALID_HANDLE_VALUE)
        {
            CloseHandle(*p);
            *p = INVALID_HANDLE_VALUE;
        }
        ++p;
    }
}

// From src/Resources/0x004C8DC0_ECFileAccess_FileAccess_FileAccess.cpp
// FUNCTION: 0x004C8DC0
ECFileAccess::FileAccess::~FileAccess()
{
    EndDirectoryWatch();
    if (handle != (void *)0xffffffff)
    {
        FlushFileBuffers(handle);
        CloseHandle(handle);
        handle = (void *)0xffffffff;
    }
    if (bufs[0] != 0)
    {
        ::operator delete(bufs[0]);
    }
    if (bufs[1] != 0)
    {
        ::operator delete(bufs[1]);
    }
}

// From src/Resources/0x004C9170_ECFileAccess_FileAccess_FileAccess.cpp
// FUNCTION: 0x004C9170
ECFileAccess::FileAccess::FileAccess(ECBase::ECString &path, unsigned int access, unsigned int disposition,
                                     int accessHint)
{
    unsigned int flags;
    switch (accessHint)
    {
    case 0:
        flags = 0x8000000;
        break;
    case 1:
        flags = 0x10000000;
        break;
    default:
        flags = 0;
        break;
    }
    bufferSize = 0;
    index = 0;
    bufs[0] = 0;
    bufs[1] = 0;
    if (path.size() <= 0)
    {
        events[0] = (void *)-1;
        events[1] = (void *)-1;
        handle = (void *)-1;
        return;
    }
    events[0] = (void *)-1;
    events[1] = (void *)-1;
    if (access == 1)
    {
        const wchar_t *name = path.c_str();
        handle = CreateFileW(name, 1, 7, 0, 3, 0x42000000, 0);
        events[0] = CreateEventW(0, 1, 0, 0);
        events[1] = CreateEventW(0, 1, 0, 0);
        if (events[0] != (void *)-1 && events[1] != (void *)-1)
        {
            ov[0].hEvent = events[0];
            ov[1].hEvent = events[1];
            return;
        }
        handle = (void *)-1;
        return;
    }
    if (access == 0x80000000)
    {
        const wchar_t *name = path.c_str();
        handle = CreateFileW(name, 0x80000000, 1, 0, disposition, flags | 0x80, 0);
        return;
    }
    int pos = path.rfind(L"\\");
    if (pos != -1)
    {
        ECFileAccess::CreateDirectory(path.CheckedSubstring(0, pos + 1), true);
    }
    const wchar_t *name = path.c_str();
    handle = CreateFileW(name, access, 3, 0, disposition, 0x80, 0);
}

// From src/Resources/0x004C9300_ECFileAccess_FileAccess_WriteWString.cpp
// FUNCTION: 0x004C9300
unsigned int ECFileAccess::FileAccess::WriteWString(const ECBase::ECString &s, unsigned int count)
{
    unsigned int result = 0;
    if (handle != (void *)0xffffffff)
    {
        unsigned __int64 start = 0;
        if (g_services != 0)
        {
            start = Clock::Microseconds();
        }
        DWORD written = 0;
        const wchar_t *p = s.c_str();
        WriteFile(handle, p, count * 2, &written, 0);
        if (start != 0)
        {
            g_FileWriteMicroseconds += Clock::Microseconds() - start;
        }
        g_FileWriteBytes += written;
        result = written >> 1;
    }
    return result;
}
