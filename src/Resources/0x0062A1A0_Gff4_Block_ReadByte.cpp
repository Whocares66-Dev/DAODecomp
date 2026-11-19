// Candidate for 0x0062A1A0 Gff4::Block::ReadByte. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class Block {
public:
    int unk0;
    int unk4;
    unsigned char* data;   // +0x08: read as an int pointer base, then indexed by offset
    static unsigned char ReadByte(void* file, unsigned int offset);
};
}

// FUNCTION: 0x0062A1A0
unsigned char Gff4::Block::ReadByte(void* file, unsigned int offset)
{
    Gff4::Block* block = (Gff4::Block*)file;
    return block->data[offset];
}
