#include "../../include/ECFileAccess/DirectoryEntry.h"

extern "C" int __cdecl _wcsnicmp(const wchar_t* a, const wchar_t* b, unsigned n);

// FUNCTION: 0x00401C50
ECFileAccess::DirectoryEntry::DirectoryEntry()
{
    unk20low = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
}

// FUNCTION: 0x004C8E30
bool ECFileAccess::DirectoryEntry::operator<(const DirectoryEntry& other) const
{
    unsigned a = other.name.length; unsigned b = name.length; unsigned maxCount = b > a ? b : a;
    wchar_t* s2 = other.name.capacity >= 8 ? other.name.chars : (wchar_t*)&other.name.chars;
    wchar_t* s1 = name.capacity >= 8 ? name.chars : (wchar_t*)&name.chars;
    int r = _wcsnicmp(s1, s2, maxCount);
    if (r != 0) {
        return r < 0;
    }
    if (unk28 != other.unk28) {
        return unk28 < other.unk28;
    }
    return unk20 < other.unk20;
}
