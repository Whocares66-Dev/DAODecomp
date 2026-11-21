#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


struct RefSub {
    void FUN_00827140(void* a, void* b);
};

class File {
public:
    void* GetTemplateView(void* out, unsigned int index);
    unsigned int GetStructAlignment(void* view);
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void* data, bool hasCount, int count);
    char pad0[0x40];
    unsigned int AllocStruct(unsigned int templateIndex, const void* data);
};
}

// FUNCTION: 0x00A2BD90
unsigned int Gff4::File::AllocStruct(unsigned int templateIndex, const void* data)
{
    int view[4];
    unsigned int out[3];
    unsigned int pair[2];
    GetTemplateView(view, templateIndex);
    unsigned int size = ((TemplateView*)view)->GetStructSize();
    unsigned int alignment = GetStructAlignment(view);
    unsigned int r = AppendData(size, alignment, data, false, 0);
    pair[0] = r;
    pair[1] = templateIndex | 0x40000000;
    ((RefSub*)((char*)this + 0x40))->FUN_00827140(out, &pair[0]);
    return r;
}
