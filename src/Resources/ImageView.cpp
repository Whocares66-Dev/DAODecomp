#include "Gff4/ImageView.h"

namespace Gff4
{
struct TemplateOut
{
    void FUN_004D5070(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
};
} // namespace Gff4

// From src/Resources/0x004D5360_Gff4_ImageView_GetRootStructReader.cpp
// FUNCTION: 0x004D5360
void *Gff4::ImageView::GetRootStructReader(void *out)
{
    unsigned int base = unk0;
    unsigned int size = unk4;
    unsigned int *o = (unsigned int *)out;
    unsigned int end = *(unsigned int *)(base + 0x18) + base;
    o[1] = size;
    o[0] = base;
    o[2] = 0;
    o[3] = end;
    if (end <= base + size)
    {
        if (end > base)
        {
            return out;
        }
    }
    o[0] = 0;
    o[1] = 0;
    o[3] = 0;
    return out;
}

// From src/Resources/0x004D53A0_Gff4_ImageView_GetTemplateView.cpp
// FUNCTION: 0x004D53A0
void *Gff4::ImageView::GetTemplateView(void *out, unsigned int index)
{
    unsigned int base = unk0;
    unsigned int p = base + (index << 4) + 0x1c;
    unsigned int e = 0;
    if (p != 0)
    {
        e = ((unsigned int *)p)[2] + base;
    }
    ((TemplateOut *)out)->FUN_004D5070(base, unk4, p, e);
    return out;
}
