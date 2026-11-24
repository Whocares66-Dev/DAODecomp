#include "Gff4/BlockRef.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {



class File {
public:
    TemplateView* GetTemplateViewRef(void* out, unsigned int index);
};




}

// FUNCTION: 0x004D9F30
unsigned int Gff4::BlockRef::GetStructLabel()
{
    unsigned int buf[4];
    Gff4::File* f = block->file;
    Gff4::TemplateView* v = f->GetTemplateViewRef(buf, offset);
    return v->GetLabel();
}
