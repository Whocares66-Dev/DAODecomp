#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"

// FUNCTION: 0x004D5070
Gff4::TemplateView *Gff4::TemplateView::Init(unsigned int base, unsigned int size, unsigned int recordAddress,
                                             unsigned int fieldsAddress)
{
    imageBase = base;
    imageSize = size;
    record = reinterpret_cast<TemplateRecord *>(recordAddress);
    fields = reinterpret_cast<void *>(fieldsAddress);
    if (base && size && recordAddress && fieldsAddress)
    {
        unsigned int end = size + base;
        if (recordAddress <= end && recordAddress > base && fieldsAddress <= end && fieldsAddress > base)
            return this;
    }
    imageBase = 0;
    imageSize = 0;
    record = 0;
    fields = 0;
    return this;
}

// From src/Resources/0x004D5360_Gff4_ImageView_GetRootStructReader.cpp
// FUNCTION: 0x004D5360
void *Gff4::ImageView::GetRootStructReader(void *out)
{
    unsigned int base = reinterpret_cast<unsigned int>(data);
    unsigned int len = size;
    unsigned int *o = (unsigned int *)out;
    unsigned int end = *(unsigned int *)(base + 0x18) + base;
    o[1] = len;
    o[0] = base;
    o[2] = 0;
    o[3] = end;
    if (end <= base + len)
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
    unsigned int base = reinterpret_cast<unsigned int>(data);
    unsigned int p = base + (index << 4) + 0x1c;
    unsigned int e = 0;
    if (p != 0)
    {
        e = ((unsigned int *)p)[2] + base;
    }
    ((TemplateView *)out)->Init(base, size, p, e);
    return out;
}
