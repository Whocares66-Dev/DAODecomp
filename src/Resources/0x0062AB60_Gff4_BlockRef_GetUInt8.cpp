#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

struct FieldSize {
    unsigned int v;
    FieldSize(unsigned int x) { v = x; }
    FieldSize(const FieldSize& o) { v = o.v; }
};

__forceinline unsigned int GetOffset(const Field* field) { return field->unk08; }

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    unsigned char ReadByteChecked(unsigned int offset, FieldSize size);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    unsigned char GetUInt8(unsigned int fieldId, unsigned char* defaultValue);
};

}

// FUNCTION: 0x0062AB60
unsigned char Gff4::BlockRef::GetUInt8(unsigned int fieldId, unsigned char* defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(fieldId));
    if (field != 0) {
        return block->ReadByteChecked(unk4 + GetOffset(field), *reinterpret_cast<const FieldSize*>(&field->typeWord));
    }
    return *defaultValue;
}
