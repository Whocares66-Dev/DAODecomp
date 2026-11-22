#include "Gff4/Field.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"

namespace Gff4 {

__forceinline unsigned int GetOffset(const Field* field)
{
    return field->unk08;
}

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;
    float ReadFloatAt(unsigned int offset, TypeWord typeWord);
};

class BlockRef {
public:
    Block* block;
    unsigned int unk4;
    unsigned int offset;
    
    float GetFloat(unsigned int fieldId, const float& defaultValue);
};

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
