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
    void WriteUint32(unsigned int offset, unsigned int* value);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void SetInt32(unsigned int fieldId, void* value);
};

}

// FUNCTION: 0x004783B0
void Gff4::BlockRef::SetInt32(unsigned int fieldId, void* value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = view.FindFieldById(fieldId);
    if (field != 0) {
        unsigned int w = field->typeWord.v;
        bool neg = ((w >> 0x1f) & 1) != 0;
        bool b29 = ((w >> 0x1d) & 1) != 0;
        bool b30 = ((w >> 0x1e) & 1) != 0;
        if (!neg && !b29 && !b30 && (w & 0xffff) == 5) {
            block->WriteUint32(field->offset + unk4, (unsigned int*)value);
        }
    }
}
