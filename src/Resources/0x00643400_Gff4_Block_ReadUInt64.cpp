// Candidate for 0x00643400 Gff4::Block::ReadUInt64. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class Block {
public:
    int unk0;
    int unk4;
    unsigned char* data;   // +0x08: indexed by offset
    static unsigned long long ReadUInt64(void* file, int offset);
};
}

// FUNCTION: 0x00643400
unsigned long long Gff4::Block::ReadUInt64(void* file, int offset)
{
    Gff4::Block* block = (Gff4::Block*)file;
    return *(unsigned long long*)(block->data + offset);
}
