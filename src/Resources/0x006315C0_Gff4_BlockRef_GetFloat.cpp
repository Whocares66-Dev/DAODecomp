#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"

namespace Gff4 {

__forceinline unsigned int GetOffset(const Field* field)
{
    return field->unk08;
}






}

// FUNCTION: 0x006315C0
float Gff4::BlockRef::GetFloat(unsigned int fieldId, const float& defaultValue)
{
    TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Field* field = static_cast<Field*>(view.FindFieldById(fieldId));
    if (field) {
        return block->ReadFloatAt(unk4 + GetOffset(field), reinterpret_cast<const TypeWord&>(field->typeWord));
    }
    return defaultValue;
}
