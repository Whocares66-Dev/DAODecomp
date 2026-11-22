#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {
struct FieldSize {
    unsigned int v;
    FieldSize(unsigned int x) { v = x; }
    FieldSize(const FieldSize& o) { v = o.v; }
};
__forceinline unsigned int GetFieldOffset(const Field* field) { return field->unk08; }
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
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(fieldId));
    if (field != 0) {
        return block->ReadUint32Checked(unk4 + GetFieldOffset(field), reinterpret_cast<const FieldSize&>(field->typeWord));
    }
    return *defaultValue;
}
