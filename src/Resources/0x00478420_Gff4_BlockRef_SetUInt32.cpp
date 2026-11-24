#include "Gff4/BlockRef.h"
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {






}

// FUNCTION: 0x00478420
void Gff4::BlockRef::SetUInt32(unsigned int fieldId, void* value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(fieldId));
    if (field != 0) {
        unsigned int flags = field->typeWord;
        unsigned char a = (unsigned char)(flags >> 31) & 1;
        if (a) return;
        unsigned char b = (unsigned char)(flags >> 29) & 1;
        if (b) return;
        unsigned char c = (unsigned char)(flags >> 30) & 1;
        if (c) return;
        if ((flags & 0xffff) == 4) {
            block->WriteUint32(field->unk08 + unk4, (unsigned int*)value);
        }
    }
}
