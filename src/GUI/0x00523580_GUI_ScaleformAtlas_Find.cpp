namespace std {
class wstring {
public:
    void* _Myproxy;
    union { wchar_t _Buf[8]; wchar_t* _Ptr; } _Bx;
    unsigned int _Mysize;
    unsigned int _Myres;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
template<class T> class vector {
public:
    int pad0[4];
    T* VectorAtOrEmpty(unsigned int index);
};
}

struct AtlasEntry {
    int index;
    float u0;
    float v0;
    float u1;
    float v1;
};

struct AtlasInfo {
    std::wstring texture;
    float u0;
    float v0;
    float u1;
    float v1;
};

template<class V> class StringMap {
public:
    int pad0[0x16];
    V* FindOrDefault(std::wstring* key);
};

namespace GUI {
class ScaleformAtlas {
public:
    StringMap<AtlasEntry> entries;
    std::vector<std::wstring> textureNames;
    AtlasInfo Find(std::wstring* name);
};
}

// FUNCTION: 0x00523580
AtlasInfo GUI::ScaleformAtlas::Find(std::wstring* name)
{
    AtlasEntry* e = entries.FindOrDefault(name);
    AtlasInfo r;
    if (e->index != -1) {
        r.texture = *textureNames.VectorAtOrEmpty(e->index);
        r.u0 = e->u0;
        r.v0 = e->v0;
        r.u1 = e->u1;
        r.v1 = e->v1;
    }
    return r;
}
