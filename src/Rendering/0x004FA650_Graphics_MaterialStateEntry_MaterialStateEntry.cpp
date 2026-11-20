#include <string>

namespace std {
template <class K, class V>
struct map {
    int pad[3];
    map(const map& other);
    ~map();
};
}

namespace Graphics {

struct MaterialStateMap {
    MaterialStateMap(const MaterialStateMap& s) : m(s.m), a(s.a), b(s.b) {}
    std::map<unsigned int, unsigned int> m;
    int a;
    int b;
};

class MaterialStateEntry {
public:
    MaterialStateEntry(const MaterialStateEntry& src);
    int unk0;
    int unk4;
    int unk8;
    unsigned char unkC;
    int unk10;
    MaterialStateMap unk14;
    std::string unk28;
};

// FUNCTION: 0x004FA650
MaterialStateEntry::MaterialStateEntry(const MaterialStateEntry& src)
    : unk0(src.unk0), unk4(src.unk4), unk8(src.unk8), unkC(src.unkC), unk10(src.unk10),
      unk14(src.unk14), unk28(src.unk28)
{
}
}
