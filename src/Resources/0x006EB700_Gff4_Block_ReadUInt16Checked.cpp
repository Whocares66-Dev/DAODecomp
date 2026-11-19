namespace Gff4 {
class Block {
public:
    char pad0[0xc];
    unsigned int size;   // +0x0C
    unsigned short ReadUInt16Checked(unsigned int offset, unsigned int unused);
};

unsigned short __cdecl ReadUInt16(void* block, unsigned int offset);
}

// FUNCTION: 0x006EB700
unsigned short Gff4::Block::ReadUInt16Checked(unsigned int offset, unsigned int unused)
{
    if (offset + 2 <= this->size) {
        return ReadUInt16(this, offset);
    }
    return 0;
}
