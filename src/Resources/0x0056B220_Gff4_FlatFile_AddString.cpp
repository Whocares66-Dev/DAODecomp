#include <wchar.h>
namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    wchar_t pad[14];
};

template <class K, class V>
struct map {
    unsigned char count(const K& key);
    unsigned int* FUN_006003E0(const K& key);
    unsigned char insert(const K& key, unsigned int* value);
};
}

namespace Gff4 {
class File {
public:
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void* data, bool hasCount, int count);
};

struct FlatFile40 {
    void FUN_00827140(unsigned int* a, unsigned int* b);
};

class FlatFile {
public:
    char pad0[0x40];
    unsigned int unk40[0x10];
    int AddString(void* name);
};
}

// FUNCTION: 0x0056B220
int Gff4::FlatFile::AddString(void* name)
{
    wchar_t* s = *(wchar_t**)name;
    if (s == 0 || *s == L'\0') {
        return -1;
    }
    std::wstring key(s);
    unsigned int result;
    std::map<std::wstring, unsigned int>* map = (std::map<std::wstring, unsigned int>*)((char*)this + 0x80);
    if (map->count(key)) {
        unsigned int* v = map->FUN_006003E0(key);
        return *v;
    }
    short* data = *(short**)name;
    unsigned int r = ((Gff4::File*)this)->AppendData(2, 2, data, true, wcslen((wchar_t*)data) + 1);
    unsigned int local40[5];
    unsigned int local44 = r;
    local40[0] = r;
    local40[1] = 0xe;
    ((Gff4::FlatFile40*)((char*)this + 0x40))->FUN_00827140(&local40[2], local40);
    map->insert(key, &local44);
    result = r;
    return result;
}

