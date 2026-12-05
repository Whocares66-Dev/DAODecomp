#include "PCH/ResourcesPCH.h"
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
