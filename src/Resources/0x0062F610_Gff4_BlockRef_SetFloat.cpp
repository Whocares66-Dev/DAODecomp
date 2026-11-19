namespace Gff4 {

struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) { v = x; }
    TypeWord(const TypeWord& o) { v = o.v; }
    ~TypeWord() {}
};

class Field {
public:
    unsigned int unk0;
    TypeWord typeWord;   // +4
    unsigned int offset; // +8
    void StoreFloat(int offset, float* value);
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
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void SetFloat(unsigned int fieldId, float* value);
};

}

// FUNCTION: 0x0062F610
void Gff4::BlockRef::SetFloat(unsigned int fieldId, float* value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = view.FindFieldById(fieldId);
    if (field != 0) {
        unsigned int t = field->typeWord.v;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg) return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29) return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30) return;
        if ((t & 0xffff) != 8) return;
        Gff4::Field* f = (Gff4::Field*)block;
        f->StoreFloat(field->offset + unk4, value);
    }
}
