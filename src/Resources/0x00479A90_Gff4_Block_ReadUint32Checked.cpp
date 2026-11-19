namespace Gff4 {
class Block {
public:
    char pad0[0xc];
    unsigned int size;   // +0x0C
    unsigned int ReadUint32Checked(unsigned int offset, int unused);
};

unsigned int __cdecl ReadUint32(void* block, unsigned int offset);
}

// FUNCTION: 0x00479A90
unsigned int Gff4::Block::ReadUint32Checked(unsigned int offset, int unused)
{
    if (offset + 4 <= this->size) {
        return ReadUint32(this, offset);
    }
    return 0;
}
