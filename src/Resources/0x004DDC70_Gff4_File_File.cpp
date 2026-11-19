// Candidate for 0x004DDC70 Gff4::File::~File. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T> struct vector {
    ~vector();   // separate function at 0x004DDC20, declared without body
};
}

namespace Gff4 {
struct Template {
    int unk0;
};

class File {
public:
    int pad0[7];                          // 0x00..0x1B
    std::vector<Template> templates;      // +0x1C, 0x10 bytes
    ~File();
};
}

// FUNCTION: 0x004DDC70
Gff4::File::~File() {}
