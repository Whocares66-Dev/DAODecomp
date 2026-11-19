namespace Gff4 {

class Block {
public:
    void FUN_004DC680(unsigned int v);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    void SetReferenceNull();
};

}

// FUNCTION: 0x0069F9F0
void Gff4::BlockRef::SetReferenceNull()
{
    block->FUN_004DC680(unk4);
}
