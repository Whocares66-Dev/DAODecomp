namespace Gff4 {

struct TypeRef {
    unsigned int v;
    TypeRef(unsigned int x) : v(x) {}
    TypeRef(const TypeRef& o) : v(o.v) {}
};

class File {
public:
    void* NewBlockFwd(TypeRef typeWord, unsigned int count, void* data);
};

class Block {
public:
    File* file;   // +0
    void FUN_004DC530(void* a, void* b);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void AllocateReferenced();
};

}

// FUNCTION: 0x00642D90
void Gff4::BlockRef::AllocateReferenced()
{
    void* p = block->file->NewBlockFwd(TypeRef(offset), 0, 0);
    block->FUN_004DC530((void*)unk4, p);
}
