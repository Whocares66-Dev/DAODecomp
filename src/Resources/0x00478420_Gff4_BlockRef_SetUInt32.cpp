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
    void SetUInt32(unsigned int fieldId, void* value);
};

}

// FUNCTION: 0x00478420
void Gff4::BlockRef::SetUInt32(unsigned int fieldId, void* value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = view.FindFieldById(fieldId);
    if (field != 0) {
        unsigned int flags = field->typeWord.v;
        unsigned char a = (unsigned char)(flags >> 31) & 1;
        if (a) return;
        unsigned char b = (unsigned char)(flags >> 29) & 1;
        if (b) return;
        unsigned char c = (unsigned char)(flags >> 30) & 1;
        if (c) return;
        if ((flags & 0xffff) == 4) {
            block->WriteUint32(field->offset + unk4, (unsigned int*)value);
        }
    }
}
