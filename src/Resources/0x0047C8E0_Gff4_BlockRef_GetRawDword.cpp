namespace Gff4 {
struct FieldSize {
    unsigned int v;
    FieldSize(unsigned int x) { v = x; }
    FieldSize(const FieldSize& o) { v = o.v; }
};
struct Field {
    unsigned int unk0;
    FieldSize size;
    unsigned int offset;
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
    File* file;
    unsigned int ReadUint32Checked(unsigned int offset, FieldSize unused);
};
class BlockRef {
public:
    Block* block;
    unsigned int unk4;
    unsigned int offset;
    unsigned int GetRawDword(unsigned int fieldId, unsigned int* defaultValue);
};
}
// FUNCTION: 0x0047C8E0
unsigned int Gff4::BlockRef::GetRawDword(unsigned int fieldId, unsigned int* defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = view.FindFieldById(fieldId);
    if (field != 0) {
        return block->ReadUint32Checked(unk4 + field->GetOffset(), field->size);
    }
    return *defaultValue;
}
