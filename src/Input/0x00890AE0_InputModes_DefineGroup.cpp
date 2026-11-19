#include <windows.h>

void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    int pad0[7];
};

template<class K, class V>
class map {
public:
    bool insert(const void* name, const V& group);
    int unk0;
    void* head;
};
}

class InputModeGroup {
public:
    InputModeGroup();
    ~InputModeGroup();
    int pad0[34];
};

class InputModes {
public:
    int* FindName(int* out, void* name);
    std::map<std::wstring, InputModeGroup> map;
    int pad8[(0xb0 - 8) / 4];
    int slots[3];
    int unk0;
    int unk4;

    void DefineGroup(void* name);
};

// FUNCTION: 0x00890AE0
void InputModes::DefineGroup(void* name)
{
    void* head = map.head;
    int out[2];
    int* p = FindName(out, name);
    if (*p == 0 || *p != (int)this) {
        _invalid_parameter_noinfo();
    }
    if (p[1] == (int)head) {
        map.insert(name, InputModeGroup());
    }
}
