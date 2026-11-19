void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    int pad0[7];
};

template<class K, class V>
class map {
public:
    void* find(void* out, void* key);
    unsigned erase(void* key);
    int unk0;
    void* head;
};
}

class InputModeGroup;

class InputModes {
public:
    int* FindName(int* out, void* name);
    void Pop(void* name);

    std::map<std::wstring, InputModeGroup> map;
    int pad8[(0xbc - 8) / 4];
    std::map<std::wstring, void*> groups;
};

// FUNCTION: 0x0088F8B0
void InputModes::Pop(void* name)
{
    void* head = map.head;
    int out[2];
    int* p = FindName(out, name);
    if (*p == 0 || *p != (int)this) {
        _invalid_parameter_noinfo();
    }
    if (p[1] != (int)head) {
        void* head2 = groups.head;
        int* q = (int*)groups.find(out, name);
        if (*q == 0 || *q != (int)&groups) {
            _invalid_parameter_noinfo();
        }
        if (q[1] != (int)head2) {
            groups.erase(name);
        }
    }
}
