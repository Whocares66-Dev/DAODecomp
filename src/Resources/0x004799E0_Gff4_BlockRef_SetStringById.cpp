#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

struct TypeWordBits {
    unsigned int code : 16;
    unsigned int mid : 13;
    unsigned int b29 : 1;
    unsigned int b30 : 1;
    unsigned int b31 : 1;
};

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    void SetString(unsigned int field, void* text);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void SetStringById(unsigned int id, void* value);
};

}

// FUNCTION: 0x004799E0
void Gff4::BlockRef::SetStringById(unsigned int id, void* value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(id));
    if (field != 0) {
        unsigned int tw = field->typeWord;
        bool neg = ((tw >> 31) & 1) != 0;
        if (!neg) {
            bool f29 = ((tw >> 29) & 1) != 0;
            if (!f29) {
                bool f30 = ((tw >> 30) & 1) != 0;
                if (!f30) {
                    if ((tw & 0xffff) == 0xe) {
                        block->SetString(field->unk08 + unk4, value);
                    }
                }
            }
        }
    }
}
