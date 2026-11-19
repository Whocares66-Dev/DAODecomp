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

namespace Graphics {
struct MaterialParameterNames : StringMap {
    int pad1[15];
    stdext::hash_map<unsigned int, std::wstring> ids;
    ~MaterialParameterNames();
};
}

// FUNCTION: 0x00506A00
Graphics::MaterialParameterNames::~MaterialParameterNames()
{
}
