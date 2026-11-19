// Candidate for 0x00702E20 Gff4::ValueRef::ReadDword. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
struct ValueBlock {
    int pad0[6];
    int base;   // +0x18
};

class ValueRef {
public:
    ValueBlock* block;  // +0
    int unk4;           // +4
    int offset;         // +8
    unsigned int ReadDword();
};
}

// FUNCTION: 0x00702E20
namespace Gff4 {
unsigned int ValueRef::ReadDword() {
    return *(unsigned int*)((char*)block + block->base + offset);
}
}
