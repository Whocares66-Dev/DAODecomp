#include <windows.h>

void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    int compare(unsigned pos, unsigned n, const wchar_t* s, unsigned count) const;
    int pad0[5];
    unsigned len;
    unsigned cap;
};

template<class K, class V>
class map {
public:
    void* _Lbound(const void* key);
    int unk0;
    void* head;
};

template<class K, class V>
class pair {
public:
    pair(const void* k, const V& v);
    ~pair();
    int pad0[0xa4 / 4];
};
}

class InputModeGroup {
public:
    InputModeGroup();
    ~InputModeGroup();
    int pad0[0x88 / 4];
};

class InputModes {
public:
    void* GroupAt(void* name);
    int* FUN_00890300(int* out, InputModes* self, int* hint, const std::pair<const std::wstring, InputModeGroup>& value);

    std::map<std::wstring, InputModeGroup> map;
    int pad8[(0xb0 - 8) / 4];
    int slots[3];
    int unk0;
    int unk4;
};

// FUNCTION: 0x008909D0
void* InputModes::GroupAt(void* name)
{
    int* it = (int*)map._Lbound(name);
    if (this == 0) {
        _invalid_parameter_noinfo();
    }
    InputModes* self = this;
    if (it != (int*)map.head) {
        unsigned klen = (unsigned)it[8];
        unsigned cap = (unsigned)it[9];
        const wchar_t* key = (cap >= 8) ? *(const wchar_t**)(it + 4) : (const wchar_t*)(it + 4);
        if (((std::wstring*)name)->compare(0, ((std::wstring*)name)->len, key, klen) >= 0) {
            goto found;
        }
    }
    {
        int out[2];
        int* r;
        self = (InputModes*)(r = FUN_00890300(out, self, it, std::pair<const std::wstring, InputModeGroup>(name, InputModeGroup())))[0], it = (int*)r[1];
    }
found:
    if (self == 0) {
        _invalid_parameter_noinfo();
    }
    if (it == (int*)self->map.head) {
        _invalid_parameter_noinfo();
    }
    return (char*)it + 0x28;
}
