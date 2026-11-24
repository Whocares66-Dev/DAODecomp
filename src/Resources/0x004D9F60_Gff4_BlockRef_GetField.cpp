#include "Gff4/BlockRef.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
#include "Gff4/File.h"
namespace Gff4 {








}

static __forceinline Gff4::TemplateView* View(Gff4::BlockRef* r, Gff4::TemplateView* out)
{
    Gff4::File* f = r->block->file;
    return f->GetTemplateViewRef(out, r->offset);
}

static __forceinline void* Find(Gff4::BlockRef* r, Gff4::TemplateView* out, unsigned int id)
{
    Gff4::File* f = r->block->file;
    return f->GetTemplateViewRef(out, r->offset)->FindFieldById(id);
}

// FUNCTION: 0x004D9F60
void* Gff4::BlockRef::GetField(unsigned int id)
{
    Gff4::TemplateView buf;
    return Find(this, &buf, id);
}
