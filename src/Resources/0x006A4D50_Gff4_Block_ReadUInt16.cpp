// Candidate for 0x006A4D50 Gff4::Block::ReadUInt16. Check: python tools/daocheck.py <this file>

namespace Gff4 {
class Block {
public:
    int unk0;
    int unk4;
    unsigned char* data;   // +0x08: read as an int pointer base, then indexed by offset
    static unsigned short ReadUInt16(void* file, int offset);
};
}

// FUNCTION: 0x006A4D50
unsigned short Gff4::Block::ReadUInt16(void* file, int offset)
{
    Gff4::Block* block = (Gff4::Block*)file;
    return *(unsigned short*)(block->data + offset);
}
