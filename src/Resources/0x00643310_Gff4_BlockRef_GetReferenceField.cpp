namespace Gff4 {

struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) { v = x; }
    TypeWord(const TypeWord& o) { v = o.v; }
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

struct Handle {
    Block* block;
    unsigned int unk4;
    TypeWord typeWord;
    Handle(Block* b, unsigned int o, TypeWord t) : block(b), unk4(o), typeWord(t) {}
    Handle() : block(0), typeWord(0) {}
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    Handle GetReferenceField(unsigned int fieldId);
};

}

// FUNCTION: 0x00643310
Gff4::Handle Gff4::BlockRef::GetReferenceField(unsigned int fieldId)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = view.FindFieldById(fieldId);
    if (field) {
        Gff4::TypeWord tw = field->typeWord;
        unsigned char ref = (unsigned char)((tw.v >> 29) & 1);
        if (ref) {
            tw.v &= 0xdfffffff;
            return Gff4::Handle(block, field->offset + unk4, tw);
        }
    }
    return Gff4::Handle();
}
