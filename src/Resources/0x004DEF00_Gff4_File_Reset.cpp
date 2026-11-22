// Candidate for 0x004DEF00 Gff4::File::Reset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Gff4/Template.h"

namespace std {
template<> class vector<Gff4::Template, allocator<Gff4::Template> > {
public:
    void* unk0;
    Gff4::Template* first;
    Gff4::Template* last;
    Gff4::Template* end;
    void _Tidy(bool release);
};
}

namespace Gff4 {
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
