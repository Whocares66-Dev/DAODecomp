namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};

template<class A, class B> struct pair {
    A first;
    B second;
    pair(const A& a, const B& b) : first(a), second(b) {}
};
}

struct StringMap {
    int pad0[2];
    unsigned char Insert(const std::wstring& key, const unsigned int& value);
    void* FUN_004C6A50(int* out, std::pair<std::wstring, unsigned int>* p);
};

// FUNCTION: 0x005CB460
unsigned char StringMap::Insert(const std::wstring& key, const unsigned int& value)
{
    std::pair<std::wstring, unsigned int> p(key, value);
    int local38[3];
    unsigned char r = *((unsigned char*)FUN_004C6A50(local38, &p) + 8);
    return r;
}
