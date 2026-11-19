namespace Gff4 {

struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) { v = x; }
    TypeWord(const TypeWord& o) { v = o.v; }
};

struct TypeWordArg {
    unsigned int v;
    TypeWordArg(unsigned int x) { v = x; }
    TypeWordArg(const TypeWordArg& o) { v = o.v; }
    ~TypeWordArg() throw() {}
};

class File {
public:
    unsigned int GetTypeSizeFwd(TypeWord typeWord);
};

class Block {
public:
    File* file;   // +0
    bool FindChild(unsigned int offset, Block** child);
    void* ReadQuaternionChecked(void* out, unsigned int offset, TypeWordArg typeWord);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    __forceinline unsigned int ElemSize() { return block->file->GetTypeSizeFwd(TypeWord(offset)); }
    void* GetListElementQuaternion(void* out, unsigned int index);
};

}

// FUNCTION: 0x00A5B330
void* Gff4::BlockRef::GetListElementQuaternion(void* out, unsigned int index)
{
    Gff4::Block* child = 0;
    if (block->FindChild(unk4, &child)) {
        index = ElemSize() * index + 4;
        child->ReadQuaternionChecked(out, index, TypeWordArg(offset));
        return out;
    }
    float* f = (float*)out;
    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 1.0f;
    return out;
}
