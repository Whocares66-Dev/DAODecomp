namespace Gff4 {

struct TypeWord {
    unsigned int value;
    TypeWord(unsigned int v) : value(v) {}
    TypeWord(const TypeWord& o) : value(o.value) {}
};

class File {
public:
    unsigned int GetTypeSizeFwd(TypeWord typeWord);
};

class Block {
public:
    File* file;   // +0
    bool FindChild(unsigned int offset, void** child);
    void SetString(unsigned int field, void* text);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void SetListElementString(int index, void* str);
};

}

// FUNCTION: 0x0069BE50
void Gff4::BlockRef::SetListElementString(int index, void* str)
{
    Gff4::Block* child = 0;
    if (block->FindChild(unk4, (void**)&child)) {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        child->SetString(size * index + 4, str);
    }
}
