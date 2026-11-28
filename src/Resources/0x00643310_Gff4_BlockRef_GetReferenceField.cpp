#include "Gff4/Field.h"        // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "Gff4/TypeWord.h"     // verified class header (tools/adopt.py)
#include "Gff4/Block.h"        // verified class header (tools/adopt.py)
namespace Gff4
{

class File
{
  public:
    void *GetTemplateViewRef(TemplateView *out, unsigned int index);
};

struct Handle
{
    Block *block;
    unsigned int unk4;
    TypeWord typeWord;
    Handle(Block *b, unsigned int o, TypeWord t) : block(b), unk4(o), typeWord(t)
    {
    }
    Handle() : block(0), typeWord(0)
    {
    }
};

class BlockRef
{
  public:
    Block *block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    Handle GetReferenceField(unsigned int fieldId);
};

} // namespace Gff4

// FUNCTION: 0x00643310
Gff4::Handle Gff4::BlockRef::GetReferenceField(unsigned int fieldId)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field)
    {
        Gff4::TypeWord tw = field->typeWord;
        unsigned char ref = (unsigned char)((tw.value >> 29) & 1);
        if (ref)
        {
            tw.value &= 0xdfffffff;
            return Gff4::Handle(block, field->unk08 + unk4, tw);
        }
    }
    return Gff4::Handle();
}
