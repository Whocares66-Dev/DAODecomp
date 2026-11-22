#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    unsigned long long ReadUInt64Checked(unsigned int offset, TypeWord typeWord);
};

class BlockRef {
public:
    Block* block;        // +0
    volatile int unk4;   // +4
    unsigned int offset; // +8
    unsigned long long GetUInt64(int fieldId, unsigned long long* defaultValue);
};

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
        return block->ReadUInt64Checked(AddOffset(unk4, static_cast<volatile Gff4::Field*>(f)->unk08), TypeWord(t));
    }
    return *defaultValue;
}
