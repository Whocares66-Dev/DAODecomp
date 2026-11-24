#include "Gff4/BlockRef.h"
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};





}

// FUNCTION: 0x004DA0C0
Gff4::RefOut Gff4::BlockRef::GetGenericRefField(unsigned int fieldId)
{
    Gff4::TemplateView view;
    Gff4::File* file = block->file;
    Gff4::Field* field = (Gff4::Field*)((Gff4::TemplateView*)file->GetTemplateViewRef(&view, offset))->FindFieldById(fieldId);
    if (field != 0) {
        unsigned char hi = (unsigned char)(field->typeWord >> 29);
        if ((hi & 1) != 0 && (field->typeWord & 0xffff) == 0xffff) {
            return Gff4::RefOut(field->unk08 + unk4, block);
        }
    }
    return Gff4::RefOut();
}

