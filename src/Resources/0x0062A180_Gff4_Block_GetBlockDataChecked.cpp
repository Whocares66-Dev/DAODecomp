namespace Gff4 {
class Block {
public:
    char pad0[0xc];
    unsigned int size;   // +0x0C
    void* GetBlockDataChecked(unsigned int offset, unsigned int unused);
    static void* __cdecl GetBlockData(void* file, unsigned int offset);
};
}

// FUNCTION: 0x0062A180
void* Gff4::Block::GetBlockDataChecked(unsigned int offset, unsigned int unused)
{
    if (offset + 4 <= this->size) {
        return GetBlockData(this, offset);
    }
    return 0;
}
