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
    void WriteByte(unsigned int offset, unsigned char* value);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void SetListUInt8(unsigned int index, unsigned char* value);
};

}

// FUNCTION: 0x004782F0
void Gff4::BlockRef::SetListUInt8(unsigned int index, unsigned char* value)
{
    Gff4::Block* child = 0;
    if (block->FindChild(unk4, &child)) {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        child->WriteByte(size * index + 4, value);
    }
}
