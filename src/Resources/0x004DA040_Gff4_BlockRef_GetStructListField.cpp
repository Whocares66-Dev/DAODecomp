#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    BlockRef* GetStructListField(BlockRef* out, unsigned int id);
    __forceinline BlockRef(Block* b, unsigned int o, TypeWord t) : block(b), unk4(o), offset(t.value) {}
};

}

// FUNCTION: 0x004DA040
Gff4::BlockRef* Gff4::BlockRef::GetStructListField(BlockRef* out, unsigned int id)
{
    Gff4::TemplateView view;
    Gff4::File* file = block->file;
    Gff4::Field* field = (Gff4::Field*)((Gff4::TemplateView*)file->GetTemplateViewRef(&view, offset))->FindFieldById(id);
    if (field != 0) {
        unsigned int flags = field->typeWord;
        bool hi = ((flags >> 31) & 1) != 0;
        bool mid = ((flags >> 30) & 1) != 0;
        if (hi && mid) {
            ((BlockRef*)out)->BlockRef::BlockRef(block, field->unk08 + unk4, TypeWord(field->typeWord & 0x7fffffff));
            return out;
        }
    }
    Gff4::BlockRef* o = (Gff4::BlockRef*)out;
    o->block = 0;
    o->unk4 = 0;
    o->offset = 0;
    return out;
}
