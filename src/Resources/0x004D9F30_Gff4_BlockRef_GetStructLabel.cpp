#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {



class File {
public:
    TemplateView* GetTemplateViewRef(void* out, unsigned int index);
};

class Block {
public:
    File* file;   // +0
};

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    unsigned int GetStructLabel();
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
