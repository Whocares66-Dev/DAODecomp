namespace std {
template<class T> class vector {
public:
    int pad0[4];
    vector(unsigned int count = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
class wstring {
public:
    int pad0[7];
    ~wstring();
};
}

namespace GUI {
struct AtlasEntry;

struct AtlasKey {
    int index;
    float x;
    float y;
    float w;
    float h;
    AtlasKey(int i, float a, float b, float c, float d) : index(i), x(a), y(b), w(c), h(d) {}
};

template<class K, class V> class DefaultHashMap {
public:
    int pad0[0x16];
    DefaultHashMap(AtlasKey k);
    ~DefaultHashMap();
};

class ScaleformAtlas {
public:
    DefaultHashMap<std::wstring, AtlasEntry> entries;
    std::vector<std::wstring> textureNames;
    ScaleformAtlas();
    ~ScaleformAtlas();
};
}

// FUNCTION: 0x005237A0
GUI::ScaleformAtlas::ScaleformAtlas()
    : entries(GUI::AtlasKey(-1, 0.0f, 0.0f, 0.0f, 0.0f)), textureNames(0)
{
}
