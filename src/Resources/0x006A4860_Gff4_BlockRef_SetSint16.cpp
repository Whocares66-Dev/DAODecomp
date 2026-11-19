namespace Gff4 {

struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) { v = x; }
    TypeWord(const TypeWord& o) { v = o.v; }
    ~TypeWord() {}
};

struct Field {
    unsigned int unk0;
    TypeWord typeWord;   // +4
    unsigned int offset; // +8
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
    void WriteUInt16(unsigned int offset, unsigned short* value);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void SetSint16(unsigned int fieldId, void* value);
};

}

// FUNCTION: 0x006A4860
void Gff4::BlockRef::SetSint16(unsigned int fieldId, void* value)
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
        if ((t & 0xffff) != 3) return;
        block->WriteUInt16(field->offset + unk4, (unsigned short*)value);
    }
}
