void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    int pad0[7];
};

template<class K, class V>
class map {
public:
    V* operator[](K* key);
    int unk0;
    void* head;
};
}

class InputModes {
public:
    void Push(std::wstring* name);
    int* FindName(int* out, std::wstring* name);
    void* GroupAt(std::wstring* name);

    int unk0;
    int unk4;
    int pad8[(0xb0 - 8) / 4];
    int slots[3];
    std::map<std::wstring, void*> groups;
};

// FUNCTION: 0x00890D40
void InputModes::Push(std::wstring* name)
{
    std::wstring* n = name;
    int head = unk4;
    int local[2];
    int* p = FindName(local, n);
    if (*p == 0 || *p != (int)this) {
        _invalid_parameter_noinfo();
    }
    if (p[1] != head) {
        void* g = GroupAt(n);
        unsigned i = 0;
        int* s = slots;
        do {
            if (*s == (int)g) {
                return;
            }
            i = i + 1;
            s = s + 1;
        } while (i < 3);
        void** e = groups[name];
        *e = g;
    }
}
