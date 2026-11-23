#include "Gff4/Field.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    void SetStringPtr(unsigned int offset, void* str);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void SetWideString(int fieldId, void* text);
};

}

// FUNCTION: 0x006432A0
void Gff4::BlockRef::SetWideString(int fieldId, void* text)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(fieldId));
    if (field != 0) {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg) return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29) return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30) return;
        if ((t & 0xffff) == 0xe) {
            block->SetStringPtr(field->unk08 + unk4, text);
        }
    }
}
