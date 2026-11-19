// Candidate for 0x004DEF00 Gff4::File::Reset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T> struct vector {
    void _Tidy(bool release);
};
}

namespace Gff4 {
struct Template {
    int unk0;
};

class File {
public:
    int pad0[5];                          // 0x00..0x13
    int unk14;                            // +0x14
    int unk18;                            // +0x18
    std::vector<Template> templates;      // +0x1C, 0x10 bytes
    void Reset();
};
}

// FUNCTION: 0x004DEF00
void Gff4::File::Reset() {
    unk14 = 0;
    unk18 = 0;
    templates._Tidy(false);
}
