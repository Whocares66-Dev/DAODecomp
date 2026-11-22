#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

class File {
public:
    TemplateView* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
};

struct GenericListRef {
    Block* block;         // +0
    unsigned int unk4;    // +4
    unsigned int flags;   // +8
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    __forceinline BlockRef(Block* b, unsigned int o, TypeWord t) : block(b), unk4(o), offset(t.value) {}
    BlockRef* GetGenericListField(BlockRef* out, unsigned int id);
};

}

// FUNCTION: 0x004DA130
Gff4::BlockRef* Gff4::BlockRef::GetGenericListField(BlockRef* out, unsigned int id)
{
    Gff4::TemplateView view;
    Gff4::File* file = block->file;
    Gff4::Field* field = static_cast<Gff4::Field*>(file->GetTemplateViewRef(&view, offset)->FindFieldById(id));
    if (field) {
        unsigned int fieldOffset = field->unk08;
        unsigned int flags = field->typeWord;
        if (((unsigned char)(flags >> 31) & 1) && ((unsigned char)(flags >> 29) & 1) && (flags & 0xffff) == 0xffff) {
            out->BlockRef::BlockRef(block, field->unk08 + unk4, TypeWord(field->typeWord & 0x7fffffff));
            return out;
        }
    }
    out->block = 0;
    out->unk4 = 0;
    out->offset = 0;
    return out;
}
