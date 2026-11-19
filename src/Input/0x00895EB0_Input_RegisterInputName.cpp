namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(wstring* other);
};
template<class K, class V>
struct map {
    void* find(void* out, K* key);
    void* operator[](K* key);
    int unk0;
};
}

void __cdecl _invalid_parameter_noinfo();

class Input {
public:
    void RegisterInputName(int* key, std::wstring* name);
    char pad0[0x2c];
    std::map<std::wstring, int> nameMap;
};

// FUNCTION: 0x00895EB0
void Input::RegisterInputName(int* key, std::wstring* name)
{
    if (this == 0)
        _invalid_parameter_noinfo();
    int iter[2];
    int* p = (int*)((std::map<int, std::wstring>*)this)->find(iter, key);
    if (*p == 0 || *p != (int)this)
        _invalid_parameter_noinfo();
    ((std::wstring*)((std::map<int, std::wstring>*)this)->operator[](key))->operator=(name);
    int* q = (int*)nameMap.operator[](name);
    *q = *key;
}
