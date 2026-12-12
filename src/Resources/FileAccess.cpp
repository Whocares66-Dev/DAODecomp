// The original translation unit of the object 0x004C89D0..0x004C9E30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "ECFileAccess/FileAccess.h"
#include "ECBase/ECString.h"
#include "Clock.h"
#include "EngineServices.h"
#include "ECFileAccess/DirectoryEntry.h"
#include <new>
#include "ECBase/ECList.h"
#include <wchar.h>
#undef RemoveDirectory
#undef DeleteFile
#undef CopyFile

extern EngineServices *g_services;

unsigned __int64 g_FileReadBytes;

unsigned __int64 g_FileReadMicroseconds;

unsigned __int64 g_FileWriteBytes;

unsigned __int64 g_FileWriteMicroseconds;

// From src/Resources/0x004C89D0_ECFileAccess_FileAccess_Tell.cpp
// FUNCTION: 0x004C89D0
unsigned int ECFileAccess::FileAccess::Tell()
{
    HANDLE h = handle;
    unsigned int r = INVALID_SET_FILE_POINTER;
    if (h != INVALID_HANDLE_VALUE)
    {
        r = SetFilePointer(h, 0, 0, FILE_CURRENT);
    }
    return r;
}

// From src/Resources/0x004C89F0_ECFileAccess_FileAccess_Seek.cpp
// FUNCTION: 0x004C89F0
unsigned long ECFileAccess::FileAccess::Seek(unsigned char origin, long distance, long distanceHigh)
{
    HANDLE hFile = handle;
    DWORD result = INVALID_SET_FILE_POINTER;
    if (hFile != INVALID_HANDLE_VALUE)
    {
        LARGE_INTEGER dist;
        dist.LowPart = distance;
        dist.HighPart = distanceHigh;
        result = SetFilePointer(hFile, dist.LowPart, &dist.HighPart, origin);
    }
    return result;
}

// From src/Resources/0x004C8A30_ECFileAccess_FileAccess_Size.cpp
// FUNCTION: 0x004C8A30
unsigned int ECFileAccess::FileAccess::Size()
{
    HANDLE hFile = handle;
    unsigned int result = INVALID_FILE_SIZE;
    if (hFile != INVALID_HANDLE_VALUE)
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
    HANDLE hFile = handle;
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
unsigned int ECFileAccess::FileAccess::Write(const void *buffer, unsigned int elementSize, unsigned int count)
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
        WriteFile(handle, buffer, elementSize * count, &written, 0);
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
    const wchar_t bom = L'\xfeff';
    if (handle != INVALID_HANDLE_VALUE)
    {
        if (Tell() == 0)
        {
            if (Write(&bom, sizeof(bom), 1) == sizeof(bom))
            {
                return true;
            }
        }
    }
    return false;
}

// From src/Resources/0x004C8BB0_ECFileAccess_FileAccess_Flush.cpp
// FUNCTION: 0x004C8BB0
bool ECFileAccess::FileAccess::Flush()
{
    bool result = false;
    HANDLE hFile = handle;
    if (hFile != INVALID_HANDLE_VALUE)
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
    BOOL ok = ReadDirectoryChangesW(handle, bufs[idx], this->bufferSize, FALSE,
                                    FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME |
                                        FILE_NOTIFY_CHANGE_SIZE | FILE_NOTIFY_CHANGE_LAST_WRITE,
                                    0, &ov[idx], 0);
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
    if (WaitForSingleObject(events[idx], 0) == WAIT_OBJECT_0)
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
        if (WaitForSingleObject(events[index], 0) == WAIT_OBJECT_0)
        {
            GetOverlappedResult(handle, &ov[index], &transferred, 0);
        }
        CancelIo(handle);
    }
    HANDLE *p = events;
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

// FUNCTION: 0x004C8D40 std::_Construct<ECFileAccess::DirectoryEntry,ECFileAccess::DirectoryEntry>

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

// FUNCTION: 0x004C8E10 ECFileAccess::FileAccess::`scalar deleting destructor'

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

// FUNCTION: 0x004C8EC0 std::list<ECFileAccess::DirectoryEntry>::_Buynode

namespace ECFileAccess
{
// FUNCTION: 0x004C8F60
bool DeleteFile(const ECBase::ECString &path) throw()
{
    if (DeleteFileW(path.c_str()))
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x004C8F90
bool RemoveDirectory(const ECBase::ECString *path)
{
    if (RemoveDirectoryW(path->c_str()))
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x004C8FC0
bool CopyFile(const ECBase::ECString &source, const ECBase::ECString &destination, bool failIfExists)
{
    const wchar_t *destinationPath = destination.c_str();
    const wchar_t *sourcePath = source.c_str();
    BOOL result = CopyFileW(sourcePath, destinationPath, failIfExists);
    if (result > 0)
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x004C9010
bool __cdecl CreateDirectory(const ECBase::ECString &path, bool recursive)
{
    if (path == L".\\")
    {
        return false;
    }
    bool success = true;
    if (!recursive)
    {
        const wchar_t *p = path.c_str();
        BOOL ok = CreateDirectoryW(p, 0);
        if (ok == 0 && GetLastError() != ERROR_ALREADY_EXISTS)
        {
            success = false;
        }
    }
    else
    {
        int idx = path.Find(L"\\", 0);
        if (idx == -1)
        {
            success = CreateDirectory(path, false);
        }
        else
        {
            if (idx == 0)
            {
                idx = path.Find(L"\\", 2);
            }
            while (idx != -1)
            {
                idx = path.Find(L"\\", idx + 1);
                success = CreateDirectory(path.CheckedSubstring(0, idx), false);
            }
        }
    }
    return success;
}
} // namespace ECFileAccess

// From src/Resources/0x004C9170_ECFileAccess_FileAccess_FileAccess.cpp
// FUNCTION: 0x004C9170
ECFileAccess::FileAccess::FileAccess(const ECBase::ECString &path, unsigned int access, unsigned int disposition,
                                     int accessHint)
{
    unsigned int flags;
    switch (accessHint)
    {
    case 0:
        flags = FILE_FLAG_SEQUENTIAL_SCAN;
        break;
    case 1:
        flags = FILE_FLAG_RANDOM_ACCESS;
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
    if (access == FILE_LIST_DIRECTORY)
    {
        const wchar_t *name = path.c_str();
        handle = CreateFileW(name, FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0,
                             OPEN_EXISTING, FILE_FLAG_OVERLAPPED | FILE_FLAG_BACKUP_SEMANTICS, 0);
        events[0] = CreateEventW(0, TRUE, FALSE, 0);
        events[1] = CreateEventW(0, TRUE, FALSE, 0);
        if (events[0] != INVALID_HANDLE_VALUE && events[1] != INVALID_HANDLE_VALUE)
        {
            ov[0].hEvent = events[0];
            ov[1].hEvent = events[1];
            return;
        }
        handle = INVALID_HANDLE_VALUE;
        return;
    }
    if (access == GENERIC_READ)
    {
        const wchar_t *name = path.c_str();
        handle = CreateFileW(name, GENERIC_READ, FILE_SHARE_READ, 0, disposition, flags | FILE_ATTRIBUTE_NORMAL, 0);
        return;
    }
    int pos = path.rfind(L"\\");
    if (pos != -1)
    {
        ECFileAccess::CreateDirectory(path.CheckedSubstring(0, pos + 1), true);
    }
    const wchar_t *name = path.c_str();
    handle = CreateFileW(name, access, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, disposition, FILE_ATTRIBUTE_NORMAL, 0);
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
        WriteFile(handle, p, count * sizeof(wchar_t), &written, 0);
        if (start != 0)
        {
            g_FileWriteMicroseconds += Clock::Microseconds() - start;
        }
        g_FileWriteBytes += written;
        result = written / sizeof(wchar_t);
    }
    return result;
}

// FUNCTION: 0x004C9390 std::list<ECFileAccess::DirectoryEntry>::_Splice

// FUNCTION: 0x004C93E0 std::list<ECFileAccess::DirectoryEntry>::push_back
template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::push_back(
    const ECFileAccess::DirectoryEntry &);

// FUNCTION: 0x004C9420 std::list<ECFileAccess::DirectoryEntry>::merge

// FUNCTION: 0x004C9550 std::list<ECFileAccess::DirectoryEntry>::sort

template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();

namespace ECFileAccess
{
// FUNCTION: 0x004C97C0
bool FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern, ECBase::ECList<DirectoryEntry> &files,
               bool sort)
{
    bool result = false;
    bool done = false;
    ECBase::ECString search(path);
    DirectoryEntry entry;
    const unsigned int length = search.size();
    const unsigned int last = length - 1;
    // For an empty path the unsigned index wraps, so use the terminator.
    const wchar_t &suffix = last <= length ? search.c_str()[last] : search.c_str()[length];
    if (suffix != L'\\')
    {
        search.append(1, L'\\');
    }
    search.append(pattern);

    WIN32_FIND_DATAW data;
    HANDLE handle = FindFirstFileW(search.c_str(), &data);
    if (handle != INVALID_HANDLE_VALUE)
    {
        result = true;
        do
        {
            ECBase::ECString name;
            if (wcscmp(data.cFileName, L".") != 0 && wcscmp(data.cFileName, L"..") != 0)
            {
                entry.isDirectory = (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
                name.Assign(data.cFileName);
                entry.name = name;
                entry.fileSize = data.nFileSizeLow;
                // Convert 100-nanosecond FILETIME ticks since 1601 to Unix seconds.
                ULONGLONG ticks = data.ftLastWriteTime.dwHighDateTime;
                ticks = (ticks << 32) | data.ftLastWriteTime.dwLowDateTime;
                entry.lastWriteTime = (ticks - 116444736000000000ULL) / 10000000;
                files.push_back(entry);
            }
            if (!FindNextFileW(handle, &data))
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
bool FindAllFiles(const ECBase::ECString *path, ECBase::ECList<DirectoryEntry> *files, bool sort)
{
    return FindFiles(*path, ECBase::ECString(L"*"), *files, sort);
}

// FUNCTION: 0x004C9B10
bool __cdecl DeleteTree(const ECBase::ECString &path, bool deleteFiles, bool removeRoot, bool deleteChildFiles,
                        bool removeSubdirectories)
{
    ECBase::ECString unused;
    bool ok = true;
    ECBase::ECList<DirectoryEntry> list((DirectoryEntry()));
    ECBase::ECList<DirectoryEntry>::Cursor it;
    DirectoryEntry entry;
    ECBase::ECString dir(path);
    if (dir.Right(1) != L"\\")
        dir.append(L"\\");
    FindAllFiles(&dir, &list, false);
    entry = *list.front(&it);
    while (it.second == true && ok == true)
    {
        if (entry.isDirectory == 1)
        {
            if (deleteChildFiles || removeSubdirectories)
                ok = DeleteTree(dir + entry.name, deleteChildFiles, removeSubdirectories, deleteChildFiles,
                                removeSubdirectories);
        }
        else if (deleteFiles)
        {
            ok = DeleteFile(dir + entry.name);
        }
        entry = *list.GetNext(&it);
    }
    if (removeRoot && ok == true)
        ok = RemoveDirectory(&dir);
    return ok;
}
} // namespace ECFileAccess

// File access modes and open dispositions (0x00AF0440..0x00AF046C, immediately before ECFileAccess::FileAccess::vftable
// at 0x00AF0474).
extern const unsigned int DAT_00AF0440 = GENERIC_WRITE;
extern const unsigned int DAT_00AF0444 = GENERIC_READ;
extern const unsigned int DAT_00AF0448 = GENERIC_READ | GENERIC_WRITE;
extern const unsigned int DAT_00AF044C = FILE_LIST_DIRECTORY;
extern const unsigned int DAT_00AF0450 = CREATE_NEW;
extern const int DAT_00AF0454 = CREATE_ALWAYS;
extern const unsigned int DAT_00AF0458 = OPEN_EXISTING;
extern const unsigned int DAT_00AF045C = OPEN_ALWAYS;
extern const unsigned char DAT_00AF0460 = FILE_BEGIN;
extern const unsigned char DAT_00AF0461 = FILE_CURRENT;
extern const unsigned char DAT_00AF0462 = FILE_END;
extern const int DAT_00AF0464 = 1;
extern const unsigned int DAT_00AF0468 = 2U;
extern const unsigned int DAT_00AF046C = 3U;
