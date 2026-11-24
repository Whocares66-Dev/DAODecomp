#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {






}

__forceinline unsigned int AddOffset(int a, unsigned int b) { return a + b; }

// FUNCTION: 0x00643ED0
unsigned long long Gff4::BlockRef::GetUInt64(int fieldId, unsigned long long* defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* f = static_cast<Gff4::Field*>(view.FindFieldById(fieldId));
    if (f != 0) {
        unsigned int t = f->typeWord;
        return block->ReadUInt64Checked(AddOffset(*(volatile int*)&unk4, static_cast<volatile Gff4::Field*>(f)->unk08), TypeWord(t));
    }
    return *defaultValue;
}
