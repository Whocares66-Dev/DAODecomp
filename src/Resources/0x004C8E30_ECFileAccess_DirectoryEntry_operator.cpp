extern "C" int __cdecl _wcsnicmp(const wchar_t* a, const wchar_t* b, unsigned n);

namespace ECFileAccess {
class DirectoryEntry {
public:
    int unk00;
    wchar_t* chars;
    int unk08[3];
    unsigned length;
    unsigned capacity;
    unsigned unk1C;
    unsigned __int64 unk20;
    unsigned unk28;
    char unk2C;
    bool operator<(const DirectoryEntry& other) const;
};
}

// FUNCTION: 0x004C8E30
bool ECFileAccess::DirectoryEntry::operator<(const DirectoryEntry& other) const
{
    unsigned a = other.length; unsigned b = length; unsigned maxCount = b > a ? b : a;
    wchar_t* s2 = other.capacity >= 8 ? other.chars : (wchar_t*)&other.chars;
    wchar_t* s1 = capacity >= 8 ? chars : (wchar_t*)&chars;
    int r = _wcsnicmp(s1, s2, maxCount);
    if (r != 0) {
        return r < 0;
    }
    if (unk28 != other.unk28) {
        return unk28 < other.unk28;
    }
    return unk20 < other.unk20;
}


