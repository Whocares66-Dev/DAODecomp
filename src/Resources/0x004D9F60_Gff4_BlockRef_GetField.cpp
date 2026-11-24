#include "Gff4/BlockRef.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
namespace Gff4 {



class File {
public:
    TemplateView* GetTemplateViewRef(void* out, unsigned int index);
};




}

static __forceinline Gff4::TemplateView* View(Gff4::BlockRef* r, void* out)
{
    Gff4::File* f = r->block->file;
    return f->GetTemplateViewRef(out, r->offset);
}

static __forceinline void* Find(Gff4::BlockRef* r, void* out, unsigned int id)
{
    Gff4::File* f = r->block->file;
    return f->GetTemplateViewRef(out, r->offset)->FindFieldById(id);
}

// FUNCTION: 0x004D9F60
void* Gff4::BlockRef::GetField(unsigned int id)
{
    unsigned int buf[4];
    return Find(this, buf, id);
}
