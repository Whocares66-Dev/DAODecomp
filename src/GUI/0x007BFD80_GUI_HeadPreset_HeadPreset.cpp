namespace std {
struct wstring { };
template<class T> struct vector {
    int _Myfirst, _Mylast, _Myend, _Myalloc;
    vector(unsigned int count = 0);
    void _Tidy();
    ~vector() { _Tidy(); }
};
template<> struct vector<wstring> {
    int _Myfirst, _Mylast, _Myend, _Myalloc;
    vector(unsigned int count = 0);
    ~vector();
};
}

namespace GUI {
class HeadPreset {
public:
    struct Texture { };
    struct MaterialVector { };
    struct MaterialValue { };
    struct ModelWeight { };
    std::vector<std::wstring> names;          // +0x00
    std::vector<std::wstring> names2;         // +0x10
    std::vector<ModelWeight> weights;         // +0x20
    std::vector<MaterialValue> values;        // +0x30
    std::vector<MaterialVector> materials;    // +0x40
    std::vector<Texture> textures;            // +0x50
    HeadPreset();
    ~HeadPreset();
};
}

// FUNCTION: 0x007BFD80
GUI::HeadPreset::HeadPreset() {}
