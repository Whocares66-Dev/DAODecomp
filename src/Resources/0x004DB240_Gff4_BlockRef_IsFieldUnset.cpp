static __forceinline unsigned int Add2(unsigned int a, unsigned int b) { return a + b; }

namespace Gff4 {

struct TypeWord {
    unsigned int v;
    TypeWord(const TypeWord& o) { v = o.v; }
    TypeWord() {}
};

struct FieldDesc {
    unsigned int unk0;
    TypeWord typeWord;   // +4
    unsigned int offset; // +8
};

class TemplateView {
public:
    int pad0[4];
    void* FindFieldById(unsigned int fieldId);
};

class File {
public:
    void* GetTemplateViewRef(void* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    bool IsUnset(unsigned int offset, TypeWord typeWord);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    bool IsFieldUnset(unsigned int id);
};

}

// FUNCTION: 0x004DB240
bool Gff4::BlockRef::IsFieldUnset(unsigned int id)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::FieldDesc* fd = (Gff4::FieldDesc*)view.FindFieldById(id);
    if (fd != 0) {
        return block->IsUnset(Add2(*(volatile unsigned int*)&unk4, *(volatile unsigned int*)&fd->offset), fd->typeWord);
    }
    return true;
}
