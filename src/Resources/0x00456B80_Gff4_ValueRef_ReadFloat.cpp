// Candidate for 0x00456B80 Gff4::ValueRef::ReadFloat. Check: python tools/daocheck.py <this file>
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
    float ReadFloat();
};
}

// FUNCTION: 0x00456B80
namespace Gff4 {
float ValueRef::ReadFloat() {
    return *(float*)((char*)block + block->base + offset);
}
}
