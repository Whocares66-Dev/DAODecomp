namespace std {
struct wstring;
template<class K, class V>
struct map {
    void* find(void* out, void* key);
    void* operator[](void* key);
    int unk0;
};
}

namespace Input {
class InputNameTable {
public:
    InputNameTable();
    ~InputNameTable();
    char pad0[0x2c];
    std::map<std::wstring, int> nameMap;
    int unk30;
    char pad1[0x58 - 0x34];
    static void* Get();
    int GetId(void* name);
};
}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x005206A0
int Input::InputNameTable::GetId(void* name)
{
    int target = unk30;
    int iter[2];
    int* p = (int*)nameMap.find(iter, name);
    if (*p == 0 || *p != (int)&nameMap)
        _invalid_parameter_noinfo();
    if (p[1] == target)
        return 0;
    return *(int*)nameMap.operator[](name);
}
