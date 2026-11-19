namespace std {
struct wstring {
    int pad0[7];
    wstring();
    wstring(const wstring&);
    ~wstring();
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
};
}

// FUNCTION: 0x00506C60
Graphics::MaterialParameterNames::MaterialParameterNames()
    : StringMap(0)
{
}
