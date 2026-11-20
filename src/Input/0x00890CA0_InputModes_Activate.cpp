void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    int pad0[7];
};

template<class K, class V>
class map {
public:
    int* find(int* out, std::wstring* key);
    int unk0;
    int* head;
};
}

class InputModeGroup;

class InputModes {
public:
    int* FindName(int* out, std::wstring* name);
    void* GroupAt(std::wstring* name);
    void Activate(int* slot, std::wstring* name);

    int unk0;
    int unk4;
    int pad8[(0xb0 - 8) / 4];
    int slots[3];
    std::map<std::wstring, void*> groups;
};

// FUNCTION: 0x00890CA0
void InputModes::Activate(int* slot, std::wstring* name)
{
    int* p;
    int local[2];
    int iVar1 = unk4;
    p = FindName(local, name);
    if (*p == 0 || *p != (int)this) {
        _invalid_parameter_noinfo();
    }
    if (p[1] != iVar1) {
        std::map<std::wstring, void*>* groupMap = &groups;
        local[1] = (int)groupMap->head;
        int out[2];
        int* q = groupMap->find(out, name);
        if (*q == 0 || *q != (int)groupMap) {
            _invalid_parameter_noinfo();
        }
        int head = *(volatile int*)&local[1];
        if (q[1] == head) {
            void* g = GroupAt(name);
            if (*(void**)((char*)this + *slot * 4 + 0xb0) != g) {
                g = GroupAt(name);
                *(void**)((char*)this + *slot * 4 + 0xb0) = g;
            }
        }
    }
}


