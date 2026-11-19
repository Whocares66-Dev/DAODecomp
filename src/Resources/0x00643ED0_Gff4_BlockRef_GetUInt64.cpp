namespace Gff4 {

struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) { v = x; }
    TypeWord(const TypeWord& o) { v = o.v; }
};

struct Field {
    unsigned int unk0;
    TypeWord typeWord;   // +4
    volatile unsigned int offset; // +8
};

struct TemplateView {
    int pad0[4];
    Field* FindFieldById(unsigned int fieldId);
};

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    unsigned long long ReadUInt64Checked(unsigned int offset, TypeWord typeWord);
};

class BlockRef {
public:
    Block* block;        // +0
    volatile int unk4;   // +4
    unsigned int offset; // +8
    unsigned long long GetUInt64(int fieldId, unsigned long long* defaultValue);
};

}

__forceinline unsigned int AddOffset(int a, unsigned int b) { return a + b; }

// FUNCTION: 0x00643ED0
unsigned long long Gff4::BlockRef::GetUInt64(int fieldId, unsigned long long* defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* f = view.FindFieldById(fieldId);
    if (f != 0) {
        unsigned int t = f->typeWord.v;
        return block->ReadUInt64Checked(AddOffset(unk4, f->offset), TypeWord(t));
    }
    return *defaultValue;
}
