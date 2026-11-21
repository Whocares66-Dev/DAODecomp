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
};

class BlockRef {
public:
    Block* block;         // +0
    int unk4;            // +4
    unsigned int offset; // +8
    __forceinline BlockRef(Block* b, int u, unsigned int o) { unk4 = u; block = b; offset = o; }
    void* GetStructListElement(void* out, unsigned int index);
};

}

// FUNCTION: 0x004DB2E0
void* Gff4::BlockRef::GetStructListElement(void* out, unsigned int index)
{
    Block* volatile child = 0;
    if (((Gff4::Block*)block)->FindChild(unk4, (Block**)&child)) {
        int size = ((Gff4::Block*)block)->file->GetTypeSizeFwd(TypeWord(offset));
        ((Gff4::BlockRef*)out)->Gff4::BlockRef::BlockRef(child, size * (int)index + 4, offset & 0xbfffffff);
        return out;
    }
    Gff4::BlockRef* o = (Gff4::BlockRef*)out;
    o->block = 0;
    o->unk4 = 0;
    o->offset = 0;
    return out;
}


