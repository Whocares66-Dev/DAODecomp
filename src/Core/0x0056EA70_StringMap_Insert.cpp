namespace Math {
struct Vector4f { float x, y, z, w; };
}

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};

template<class T> struct vector;

template<> struct vector<void*> {
    int pad[4];
    vector();
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};

template<class A, class B> struct pair {
    A first;
    B second;
    pair(const A& a, const B& b);
};
}

struct InsertResult {
    int a;
    int b;
    bool second;
};

struct StringMap {
    int pad0[0x12];
    InsertResult* FUN_0056E2F0(InsertResult* out, const std::pair<std::wstring, std::vector<void*> >& pr);
    bool Insert(const std::wstring& key, const std::vector<void*>& value);
};

// FUNCTION: 0x0056EA70
bool StringMap::Insert(const std::wstring& key, const std::vector<void*>& value)
{
    InsertResult res;
    bool ok = FUN_0056E2F0(&res, std::pair<std::wstring, std::vector<void*> >(key, value))->second;
    return ok;
}
