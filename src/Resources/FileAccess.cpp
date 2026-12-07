// The original translation unit of the object 0x004C89D0..0x004C9E30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "ECFileAccess/FileAccess.h"
#include "ECBase/ECString.h"

class EngineServices;

extern EngineServices *g_services;

unsigned __int64 g_FileReadBytes;

unsigned __int64 g_FileReadMicroseconds;

namespace Clock
{
unsigned __int64 Microseconds();

} // namespace Clock
unsigned __int64 g_FileWriteBytes;

unsigned __int64 g_FileWriteMicroseconds;

using ECFileAccess::FileAccess;

namespace ECFileAccess
{
bool CreateDirectory(const ECBase::ECString &path, bool recursive);

} // namespace ECFileAccess
#include "ECFileAccess/DirectoryEntry.h"
#include <new>

extern "C" int __cdecl _wcsnicmp(const wchar_t *a, const wchar_t *b, unsigned n);

#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include <wchar.h>
#undef RemoveDirectory
#undef DeleteFile
#undef CopyFile
#include "ECFileAccess/Aliases.h"
#include "EngineServices.h"

template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();

template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::push_back(
    const ECFileAccess::DirectoryEntry &);

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(0)
{
}

extern ECBase::ECString g_emptyString;

namespace ECFileAccess
{
bool __stdcall FindLanguageEntry(const ECBase::ECString *path, void *unused, ECBase::ECString *wanted,
                                 ECBase::ECDynArray<ECBase::ECString> *fallbacks, ECBase::ECString *out);

bool DeleteFile(const ECBase::ECString &path) throw();

bool RemoveDirectory(const ECBase::ECString *path);

bool CopyFile(const ECBase::ECString &source, const ECBase::ECString &destination, bool failIfExists);

bool FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern, ECBase::ECList<DirectoryEntry> &files,
               bool sort);

bool FindAllFiles(const ECBase::ECString *path, ECBase::ECList<DirectoryEntry> *files, bool sort);

bool DeleteTree(const ECBase::ECString &path, bool a, bool b, bool c, bool d);

} // namespace ECFileAccess
static __forceinline const wchar_t &LastPathCharacter(const ECBase::ECString &path)
{
    unsigned int length = path.size();
    unsigned int index = length - 1;
    if (index <= length)
    {
        return path.c_str()[index];
    }
    return path.c_str()[length];
}

// From src/Resources/0x004C89D0_ECFileAccess_FileAccess_Tell.cpp
// FUNCTION: 0x004C89D0
unsigned int ECFileAccess::FileAccess::Tell()
{
    void *h = handle;
    unsigned int r = 0xffffffff;
    if (h != INVALID_HANDLE_VALUE)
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
    if (handle != INVALID_HANDLE_VALUE)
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
    if (handle != INVALID_HANDLE_VALUE)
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
    if (handle != INVALID_HANDLE_VALUE)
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
    if (handle != INVALID_HANDLE_VALUE)
    {
        FlushFileBuffers(handle);
        CloseHandle(handle);
        handle = INVALID_HANDLE_VALUE;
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

// FUNCTION: 0x004C8E30
bool ECFileAccess::DirectoryEntry::operator<(const DirectoryEntry &other) const
{
    unsigned a = other.name.size();
    unsigned b = name.size();
    unsigned maxCount = b > a ? b : a;
    const wchar_t *s2 = other.name.c_str();
    const wchar_t *s1 = name.c_str();
    int r = _wcsnicmp(s1, s2, maxCount);
    if (r != 0)
    {
        return r < 0;
    }
    if (fileSize != other.fileSize)
    {
        return fileSize < other.fileSize;
    }
    return lastWriteTime < other.lastWriteTime;
}

// FUNCTION: 0x004C8F60
bool ECFileAccess::DeleteFile(const ECBase::ECString &path) throw()
{
    if (DeleteFileW(path.c_str()))
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x004C8F90
bool ECFileAccess::RemoveDirectory(const ECBase::ECString *path)
{
    if (RemoveDirectoryW(path->c_str()))
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x004C8FC0
bool ECFileAccess::CopyFile(const ECBase::ECString &source, const ECBase::ECString &destination, bool failIfExists)
{
    const wchar_t *destinationPath = destination.c_str();
    const wchar_t *sourcePath = source.c_str();
    int result = CopyFileW(sourcePath, destinationPath, failIfExists);
    if (result > 0)
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x004C9010
bool __cdecl ECFileAccess::CreateDirectory(const ECBase::ECString &pathRef, bool recursive)
{
    ECBase::ECString *s = const_cast<ECBase::ECString *>(&pathRef);
    if (s->operator==(L".\\"))
    {
        return false;
    }
    bool bl = true;
    if (!recursive)
    {
        const wchar_t *p = s->c_str();
        BOOL ok = CreateDirectoryW(p, 0);
        if (ok == 0 && GetLastError() != 0xb7)
        {
            bl = false;
        }
    }
    else
    {
        int idx = s->Find(L"\\", 0);
        if (idx == -1)
        {
            bl = CreateDirectory(pathRef, false);
        }
        else
        {
            if (idx == 0)
            {
                idx = s->Find(L"\\", 2);
            }
            while (idx != -1)
            {
                idx = s->Find(L"\\", idx + 1);
                bl = CreateDirectory(s->CheckedSubstring(0, idx), false);
            }
        }
    }
    return bl;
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
        events[0] = INVALID_HANDLE_VALUE;
        events[1] = INVALID_HANDLE_VALUE;
        handle = INVALID_HANDLE_VALUE;
        return;
    }
    events[0] = INVALID_HANDLE_VALUE;
    events[1] = INVALID_HANDLE_VALUE;
    if (access == 1)
    {
        const wchar_t *name = path.c_str();
        handle = CreateFileW(name, 1, 7, 0, 3, 0x42000000, 0);
        events[0] = CreateEventW(0, 1, 0, 0);
        events[1] = CreateEventW(0, 1, 0, 0);
        if (events[0] != INVALID_HANDLE_VALUE && events[1] != INVALID_HANDLE_VALUE)
        {
            ov[0].hEvent = events[0];
            ov[1].hEvent = events[1];
            return;
        }
        handle = INVALID_HANDLE_VALUE;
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
    if (handle != INVALID_HANDLE_VALUE)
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

// FUNCTION: 0x004C93E0 std::list<ECFileAccess::DirectoryEntry>::push_back

// FUNCTION: 0x004C9550 std::list<ECFileAccess::DirectoryEntry>::sort

// FUNCTION: 0x004C97C0
bool ECFileAccess::FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern,
                             ECBase::ECList<DirectoryEntry> &files, bool sort)
{
    bool result = false;
    bool done = false;
    ECBase::ECString search(path);
    DirectoryEntry entry;
    if (LastPathCharacter(search) != L'\\')
    {
        search.ECBase::PoolString::append(1, L'\\');
    }
    search.append(pattern);

    WIN32_FIND_DATAW data;
    HANDLE handle = FindFirstFileW(search.c_str(), &data);
    if (handle != INVALID_HANDLE_VALUE)
    {
        BOOL(WINAPI * nextFile)(HANDLE, LPWIN32_FIND_DATAW) = FindNextFileW;
        result = true;
        do
        {
            ECBase::ECString name;
            if (wcscmp(data.cFileName, L".") != 0 && wcscmp(data.cFileName, L"..") != 0)
            {
                entry.isDirectory = (data.dwFileAttributes >> 4) & 1;
                name.Assign(data.cFileName);
                entry.name = name;
                entry.fileSize = data.nFileSizeLow;
                entry.lastWriteTime = (((unsigned __int64)data.ftLastWriteTime.dwHighDateTime << 32) |
                                       data.ftLastWriteTime.dwLowDateTime) -
                                      116444736000000000ULL;
                entry.lastWriteTime /= 10000000;
                files.push_back(entry);
            }
            if (!nextFile(handle, &data))
            {
                if (GetLastError() != ERROR_NO_MORE_FILES)
                {
                    done = true;
                    result = false;
                }
                else
                {
                    done = true;
                }
            }
        } while (!done);
        if (sort)
        {
            files.sort();
        }
        FindClose(handle);
    }
    return result;
}

// FUNCTION: 0x004C9A90
bool ECFileAccess::FindAllFiles(const ECBase::ECString *path, ECBase::ECList<DirectoryEntry> *files, bool sort)
{
    return FindFiles(*path, ECBase::ECString(L"*"), *files, sort);
}

// FUNCTION: 0x004C9B10
bool __cdecl ECFileAccess::DeleteTree(const ECBase::ECString &path, bool a, bool b, bool c, bool d)
{
    ECBase::ECString unused;
    bool ok = true;
    ECBase::ECList<DirectoryEntry> list((DirectoryEntry()));
    ECBase::ECList<DirectoryEntry>::Cursor it;
    DirectoryEntry entry;
    ECBase::ECString dir(path);
    if (dir.Right(1) != L"\\")
        dir.append(L"\\");
    FindAllFiles(&dir, &list, 0);
    entry = *list.front(&it);
    while (it.second == true && ok == true)
    {
        if (entry.isDirectory == true)
        {
            if (c || d)
                ok = DeleteTree(dir + entry.name, c, d, c, d);
        }
        else if (a)
        {
            ok = DeleteFile(dir + entry.name);
        }
        entry = *list.GetNext(&it);
    }
    if (b && ok == true)
        ok = RemoveDirectory(&dir);
    return ok;
}

// File access modes and open dispositions (0x00AF0440..0x00AF046C, immediately before ECFileAccess::FileAccess::vftable
// at 0x00AF0474).
extern const unsigned int DAT_00AF0440 = 0x40000000U;
extern const unsigned int DAT_00AF0444 = 0x80000000U;
extern const unsigned int DAT_00AF0448 = 0xC0000000U;
extern const unsigned int DAT_00AF044C = 1U;
extern const unsigned int DAT_00AF0450 = 1U;
extern const int DAT_00AF0454 = 2;
extern const unsigned int DAT_00AF0458 = 3U;
extern const unsigned int DAT_00AF045C = 4U;
extern const unsigned char DAT_00AF0460 = 0;
extern const unsigned char DAT_00AF0461 = 1;
extern const unsigned char DAT_00AF0462 = 2;
extern const int DAT_00AF0464 = 1;
extern const unsigned int DAT_00AF0468 = 2U;
extern const unsigned int DAT_00AF046C = 3U;
