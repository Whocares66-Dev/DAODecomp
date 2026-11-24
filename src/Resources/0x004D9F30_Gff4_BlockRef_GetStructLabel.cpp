#include "Gff4/BlockRef.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
#include "Gff4/File.h"
namespace Gff4 {








}

// FUNCTION: 0x004D9F30
unsigned int Gff4::BlockRef::GetStructLabel()
{
    Gff4::TemplateView buf;
    Gff4::File* f = block->file;
    Gff4::TemplateView* v = f->GetTemplateViewRef(&buf, offset);
    return v->GetLabel();
}
