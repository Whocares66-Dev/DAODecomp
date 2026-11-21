namespace Gff4 {

class Block;
class Size4 {
public:
    unsigned int value;
    __forceinline Size4(unsigned int v, Block*& selected, Block* input) { selected = input; value = v; }
    Size4(const Size4& o) : value(o.value) {}
};

class Block {
public:
    unsigned int ReadUint32Checked(unsigned int offset, Size4 unused);
    bool FindChild(unsigned int offset, Block** child);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int GetListCount();
};

}

// FUNCTION: 0x004DB2A0
unsigned int Gff4::BlockRef::GetListCount()
{
    Block* child = 0;
    if (block->FindChild(unk4, &child)) {
        Block* selected = 0;
        return selected->ReadUint32Checked(0, Size4(4,selected,child));
    }
    return 0;
}
