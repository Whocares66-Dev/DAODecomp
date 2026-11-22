#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {



__forceinline unsigned int GetOffset(const Field* field) { return field->unk08; }

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    unsigned short ReadUInt16Checked(unsigned int offset, TypeWord typeWord);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    unsigned short GetUInt16(int fieldId, short* defaultValue);
};

}

// FUNCTION: 0x006AD530
unsigned short Gff4::BlockRef::GetUInt16(int fieldId, short* defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(fieldId));
    if (field != 0) {
        return block->ReadUInt16Checked(unk4 + GetOffset(field), reinterpret_cast<const TypeWord&>(field->typeWord));
    }
    return *defaultValue;
}
