namespace std {
struct wstring {
    int pad0[7];
    wstring();
    wstring(const wstring&);
    ~wstring();
};
}

namespace stdext {
template<class K, class V> struct hash_map {
    int pad[4];
    ~hash_map();
};
}

struct StringMap {
    int pad[3];
    StringMap(int pred);
    ~StringMap();
};

template<class T> struct IdMap {
    int pad[4];
    IdMap(T value = T());
};

namespace Graphics {
struct MaterialParameterNames : StringMap {
    int pad1[15];
    IdMap<std::wstring> ids;
    MaterialParameterNames();
    ~MaterialParameterNames();
    static MaterialParameterNames* Get();
};
}

// FUNCTION: 0x00506CD0
Graphics::MaterialParameterNames* Graphics::MaterialParameterNames::Get()
{
    static MaterialParameterNames s_instance;
    return &s_instance;
}
