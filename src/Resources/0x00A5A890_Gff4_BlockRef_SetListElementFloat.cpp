namespace Gff4 {

class Field {
public:
    void StoreFloat(int offset, float* value);
};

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
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void SetListElementFloat(unsigned int index, float* value);
};

}

// FUNCTION: 0x00A5A890
void Gff4::BlockRef::SetListElementFloat(unsigned int index, float* value)
{
    void* child = 0;
    if (block->FindChild(unk4, &child)) {
        unsigned int size = block->file->GetTypeSizeFwd(Gff4::TypeWord(offset));
        Gff4::Field* f = (Gff4::Field*)child;
        f->StoreFloat(size * index + 4, value);
    }
}
