// Candidate for 0x004785E0 Gff4::ReadUint32. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
struct Block {
    int pad0[2];
    int base;   // +0x8
};
}

// FUNCTION: 0x004785E0
namespace Gff4 {
unsigned int ReadUint32(void* block, unsigned int offset) {
    return *(unsigned int*)(offset + ((Block*)block)->base);
}
}
