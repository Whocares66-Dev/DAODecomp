namespace Gff4 {
class Block {
public:
    char pad0[0xc];
    unsigned int size;
    unsigned char ReadByteChecked(unsigned int offset, int unused);
    static unsigned char __cdecl ReadByte(void* file, unsigned int offset);
};
}

// FUNCTION: 0x00479AB0
unsigned char Gff4::Block::ReadByteChecked(unsigned int offset, int unused)
{
    if (offset + 1 <= this->size) {
        return ReadByte(this, offset);
    }
    return 0;
}
