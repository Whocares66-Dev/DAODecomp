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
    __forceinline unsigned int GetOffset() const { return offset; }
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
    void* ReadVector3Checked(void* out, unsigned int offset, TypeWord typeWord);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void* ReadVector3ById(void* out, unsigned int label, void* defaultValue);
};

}

// FUNCTION: 0x005FF7A0
void* Gff4::BlockRef::ReadVector3ById(void* out, unsigned int label, void* defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = view.FindFieldById(label);
    if (field != 0) {
        block->ReadVector3Checked(out, unk4 + field->GetOffset(), field->typeWord);
        return out;
    }
    float* o = (float*)out;
    float* d = (float*)defaultValue;
    o[0] = d[0];
    o[1] = d[1];
    o[2] = d[2];
    return out;
}
