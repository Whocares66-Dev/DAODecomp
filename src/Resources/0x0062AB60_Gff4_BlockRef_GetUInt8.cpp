#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {



__forceinline unsigned int GetOffset(const Field* field) { return field->unk08; }






}

// FUNCTION: 0x0062AB60
unsigned char Gff4::BlockRef::GetUInt8(unsigned int fieldId, unsigned char* defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(fieldId));
    if (field != 0) {
        return block->ReadByteChecked(unk4 + GetOffset(field), reinterpret_cast<const TypeWord&>(field->typeWord));
    }
    return *defaultValue;
}
