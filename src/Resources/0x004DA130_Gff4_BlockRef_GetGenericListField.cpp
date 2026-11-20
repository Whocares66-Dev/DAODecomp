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
    TemplateView* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
};

struct GenericListRef {
    Block* block;         // +0
    unsigned int unk4;    // +4
    unsigned int flags;   // +8
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    __forceinline BlockRef(Block* b, unsigned int o, TypeWord t) : block(b), unk4(o), offset(t.v) {}
    BlockRef* GetGenericListField(BlockRef* out, unsigned int id);
};

}

// FUNCTION: 0x004DA130
Gff4::BlockRef* Gff4::BlockRef::GetGenericListField(BlockRef* out, unsigned int id)
{
    Gff4::TemplateView view;
    Gff4::File* file = block->file;
    Gff4::Field* field = file->GetTemplateViewRef(&view, offset)->FindFieldById(id);
    if (field) {
        unsigned int fieldOffset = field->offset;
        unsigned int flags = field->typeWord.v;
        if (((unsigned char)(flags >> 31) & 1) && ((unsigned char)(flags >> 29) & 1) && (flags & 0xffff) == 0xffff) {
            out->BlockRef::BlockRef(block, field->offset + unk4, field->typeWord.Unref());
            return out;
        }
    }
    out->block = 0;
    out->unk4 = 0;
    out->offset = 0;
    return out;
}
