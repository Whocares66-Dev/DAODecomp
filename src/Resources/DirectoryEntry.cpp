#include "ECFileAccess/DirectoryEntry.h"
#include <new>

extern "C" int __cdecl _wcsnicmp(const wchar_t *a, const wchar_t *b, unsigned n);

// FUNCTION: 0x00401C50
inline __declspec(noinline) ECFileAccess::DirectoryEntry::DirectoryEntry()
{
    lastWriteTime = 0;
    fileSize = 0;
    isDirectory = 0;
}

ECFileAccess::DirectoryEntry *dao_emit_DirectoryEntry_ctor(void *mem)
{
    return ::new (mem) ECFileAccess::DirectoryEntry();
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
