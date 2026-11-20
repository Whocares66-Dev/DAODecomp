namespace Gff4 {

struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) : v(x) {}
    TypeWord(const TypeWord& x) : v(x.v) {}
    __forceinline TypeWord Unref() const { return TypeWord(v & 0x7fffffff); }
};

struct Field {
    unsigned int unk0;
    TypeWord typeWord;   // +4
    unsigned int offset;  // +8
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
    BlockRef* GetStructListField(BlockRef* out, unsigned int id);
    __forceinline BlockRef(Block* b, unsigned int o, TypeWord t) : block(b), unk4(o), offset(t.v) {}
};

}

// FUNCTION: 0x004DA040
Gff4::BlockRef* Gff4::BlockRef::GetStructListField(BlockRef* out, unsigned int id)
{
    Gff4::TemplateView view;
    Gff4::File* file = block->file;
    Gff4::Field* field = ((Gff4::TemplateView*)file->GetTemplateViewRef(&view, offset))->FindFieldById(id);
    if (field != 0) {
        unsigned int flags = field->typeWord.v;
        bool hi = ((flags >> 31) & 1) != 0;
        bool mid = ((flags >> 30) & 1) != 0;
        if (hi && mid) {
            ((BlockRef*)out)->BlockRef::BlockRef(block, field->offset + unk4, field->typeWord.Unref());
            return out;
        }
    }
    Gff4::BlockRef* o = (Gff4::BlockRef*)out;
    o->block = 0;
    o->unk4 = 0;
    o->offset = 0;
    return out;
}
