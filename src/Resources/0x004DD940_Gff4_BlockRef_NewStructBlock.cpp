namespace Gff4 {

struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) { v = x; }
    TypeWord(const TypeWord& o) { v = o.v; }
};

class File {
public:
    void* NewBlockFwd(TypeWord typeWord, unsigned int count, void* data);
};

class Block {
public:
    File* file;   // +0
    void FUN_004DC530(unsigned int offset, void* child);
    void WriteUint32(unsigned int offset, unsigned int* value);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    void NewStructBlock(unsigned int structType);
};

}

// FUNCTION: 0x004DD940
void Gff4::BlockRef::NewStructBlock(unsigned int structType)
{
    unsigned int typeWord = structType | 0x40000000;
    void* pvVar1 = block->file->NewBlockFwd(TypeWord(typeWord), 0, 0);
    block->FUN_004DC530(unk4 + 4, pvVar1);
    structType = typeWord;
    block->WriteUint32(unk4, &structType);
}
