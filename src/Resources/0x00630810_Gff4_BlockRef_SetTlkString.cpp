#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
    void SetLocalisedString(unsigned int fieldId, void* localisedString);
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    void SetTlkString(unsigned int fieldId, void* value);
};

}

// FUNCTION: 0x00630810
void Gff4::BlockRef::SetTlkString(unsigned int fieldId, void* value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(fieldId));
    if (field != 0) {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (!neg) {
            bool f29 = ((t >> 29) & 1) != 0;
            if (!f29) {
                bool f30 = ((t >> 30) & 1) != 0;
                if (!f30 && (t & 0xffff) == 0x11) {
                    block->SetLocalisedString(field->unk08 + unk4, value);
                }
            }
        }
    }
}
