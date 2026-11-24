#include "Gff4/BlockRef.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {



__forceinline unsigned int GetFieldOffset(const Field* field) { return field->unk08; }






}

// FUNCTION: 0x0062A260
void* Gff4::BlockRef::GetWideStringPointer(unsigned int fieldId, void* defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(fieldId));
    if (field != 0) {
        return block->GetBlockDataChecked(unk4 + GetFieldOffset(field), reinterpret_cast<const TypeWord&>(field->typeWord));
    }
    return *(void**)defaultValue;
}



