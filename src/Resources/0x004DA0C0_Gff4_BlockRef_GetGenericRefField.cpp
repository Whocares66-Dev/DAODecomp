namespace Gff4 {

struct TypeWord {
    unsigned int v;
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
};

struct RefOut {
    Block* block;
    unsigned int offset;
    RefOut() : block(0) {}
    RefOut(unsigned int o, Block* b) : offset(o), block(b) {}
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    RefOut GetGenericRefField(unsigned int fieldId);
};

}

// FUNCTION: 0x004DA0C0
Gff4::RefOut Gff4::BlockRef::GetGenericRefField(unsigned int fieldId)
{
    Gff4::TemplateView view;
    Gff4::File* file = block->file;
    Gff4::Field* field = ((Gff4::TemplateView*)file->GetTemplateViewRef(&view, offset))->FindFieldById(fieldId);
    if (field != 0) {
        unsigned char hi = (unsigned char)(field->typeWord.v >> 29);
        if ((hi & 1) != 0 && (field->typeWord.v & 0xffff) == 0xffff) {
            return Gff4::RefOut(field->offset + unk4, block);
        }
    }
    return Gff4::RefOut();
}
