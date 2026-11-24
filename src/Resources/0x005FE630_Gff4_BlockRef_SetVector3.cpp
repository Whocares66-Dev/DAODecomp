#include "Gff4/BlockRef.h"
#include <xmmintrin.h>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/File.h"

namespace Gff4 {






}

// FUNCTION: 0x005FE630
void Gff4::BlockRef::SetVector3(unsigned int label, void* value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(label));
    if (field != 0) {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg) return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29) return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30) return;
        if ((t & 0xffff) != 10) return;
        block->WriteVector4AlignedAt(field->unk08 + unk4, (__m128*)value);
    }
}
