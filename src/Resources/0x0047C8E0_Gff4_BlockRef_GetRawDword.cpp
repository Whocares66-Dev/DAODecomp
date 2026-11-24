#include "Gff4/BlockRef.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {

__forceinline unsigned int GetFieldOffset(const Field* field) { return field->unk08; }


}
// FUNCTION: 0x0047C8E0
unsigned int Gff4::BlockRef::GetRawDword(unsigned int fieldId, unsigned int* defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(fieldId));
    if (field != 0) {
        return block->ReadUint32Checked(unk4 + GetFieldOffset(field), reinterpret_cast<const TypeWord&>(field->typeWord));
    }
    return *defaultValue;
}
