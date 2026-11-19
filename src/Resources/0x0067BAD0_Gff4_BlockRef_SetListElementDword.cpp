namespace Gff4 {

struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) : v(x) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};

class File {
public:
    unsigned int GetTypeSizeFwd(TypeWord typeWord);
};

class Block {
public:
    File* file;   // +0
    bool FindChild(unsigned int offset, void** child);
    void WriteUint32(unsigned int offset, unsigned int* value);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void SetListElementDword(int index, int* value);
};

}

// FUNCTION: 0x0067BAD0
void Gff4::BlockRef::SetListElementDword(int index, int* value)
{
    Gff4::Block* child = 0;
    if (block->FindChild(unk4, (void**)&child)) {
        unsigned int size = block->file->GetTypeSizeFwd(Gff4::TypeWord(offset));
        child->WriteUint32(size * index + 4, (unsigned int*)value);
    }
}
