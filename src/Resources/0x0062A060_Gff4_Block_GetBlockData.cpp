namespace Gff4 {
class Block {
public:
    char pad0[0x8];
    void* data;          // +0x08
    unsigned int size;   // +0x0C
    bool FindChild(unsigned int offset, void** child);
    static void* __cdecl GetBlockData(void* file, unsigned int offset);
};
}

// FUNCTION: 0x0062A060
void* __cdecl Gff4::Block::GetBlockData(void* file, unsigned int offset)
{
    Gff4::Block* block = (Gff4::Block*)file;
    void* child = 0;
    if (block->FindChild(offset, &child)) {
        return (char*)((Gff4::Block*)child)->data + 4;
    }
    return 0;
}
