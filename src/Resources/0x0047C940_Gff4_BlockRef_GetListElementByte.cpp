namespace Gff4 {

struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) { v = x; }
    TypeWord(const TypeWord& o) { v = o.v; }
};

class File {
public:
    unsigned int GetTypeSizeFwd(TypeWord typeWord);
};

class Block {
public:
    File* file;   // +0
    bool FindChild(unsigned int offset, Block** child);
    unsigned char ReadByteChecked(unsigned int offset, TypeWord typeWord);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    unsigned char GetListElementByte(int index);
};

}

// FUNCTION: 0x0047C940
unsigned char Gff4::BlockRef::GetListElementByte(int index)
{
    Gff4::Block* child = 0;
    if (block->FindChild(unk4, &child)) {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        return child->ReadByteChecked(size * index + 4, TypeWord(offset));
    }
    return 0;
}
