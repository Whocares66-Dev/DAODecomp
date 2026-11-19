namespace Gff4 {

struct TemplateViewField {
    unsigned int unk0;
    unsigned int typeWord;   // +4
    unsigned int offset;     // +8
};

struct TemplateView {
    int pad0[4];
    TemplateViewField* FindFieldById(unsigned int fieldId);
};

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    void SetStringPtr(unsigned int offset, void* str);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void SetWideString(int fieldId, void* text);
};

}

// FUNCTION: 0x006432A0
void Gff4::BlockRef::SetWideString(int fieldId, void* text)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::TemplateViewField* field = view.FindFieldById(fieldId);
    if (field != 0) {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg) return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29) return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30) return;
        if ((t & 0xffff) == 0xe) {
            block->SetStringPtr(field->offset + unk4, text);
        }
    }
}
