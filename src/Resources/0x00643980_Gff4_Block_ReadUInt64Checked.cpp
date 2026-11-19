namespace Gff4 {
class Block {
public:
    char pad0[0xc];
    unsigned int size;   // +0x0C
    unsigned long long ReadUInt64Checked(unsigned int offset, int unused);
    static unsigned long long __cdecl ReadUInt64(void* block, unsigned int offset);
};
}

// FUNCTION: 0x00643980
unsigned long long Gff4::Block::ReadUInt64Checked(unsigned int offset, int unused)
{
    if (offset + 8 <= this->size) {
        return Gff4::Block::ReadUInt64(this, offset);
    }
    return 0;
}
