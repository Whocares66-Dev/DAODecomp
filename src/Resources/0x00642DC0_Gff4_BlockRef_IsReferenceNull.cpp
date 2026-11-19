namespace Gff4 {

class Block {
public:
    bool FindChild(unsigned int offset, void** child);
};

class BlockRef {
public:
    Block* block;          // +0
    unsigned int offset;   // +4
    bool IsReferenceNull();
};

}

// FUNCTION: 0x00642DC0
bool Gff4::BlockRef::IsReferenceNull()
{
    void* local = 0;
    bool r = block->FindChild(offset, &local);
    return !r;
}
