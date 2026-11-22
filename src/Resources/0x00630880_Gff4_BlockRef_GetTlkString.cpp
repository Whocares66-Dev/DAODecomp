#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "LocString.h"

namespace Gff4 {

static __forceinline unsigned int GetOffset(const Field* field) { return field->unk08; }

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    LocString ReadTlkStringAt(unsigned int offset, TypeWord typeWord);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    LocString GetTlkString(unsigned int id, const LocString& defaultValue);
};


}

// FUNCTION: 0x00630880
LocString Gff4::BlockRef::GetTlkString(unsigned int id, const LocString& defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(id));
    if (field != 0) {
        return block->ReadTlkStringAt( unk4 + GetOffset(field), TypeWord(field->typeWord));
    }
    return defaultValue;
}
