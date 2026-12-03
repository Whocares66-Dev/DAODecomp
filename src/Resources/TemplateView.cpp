#include "Gff4/TemplateView.h"

// From src/Resources/0x004D51D0_Gff4_TemplateView_GetLabel.cpp
// FUNCTION: 0x004D51D0
int Gff4::TemplateView::GetLabel()
{
    if (record != 0)
        return record->label;
    return -1;
}

// From src/Resources/0x004D51E0_Gff4_TemplateView_GetFieldCount.cpp
// FUNCTION: 0x004D51E0
int Gff4::TemplateView::GetFieldCount() const
{
    if (record != 0)
    {
        return record->fieldCount;
    }
    return 0;
}

// From src/Resources/0x004D51F0_Gff4_TemplateView_GetStructSize.cpp
// FUNCTION: 0x004D51F0
int Gff4::TemplateView::GetStructSize()
{
    if (record != 0)
    {
        return record->structSize;
    }
    return 0;
}

// From src/Resources/0x004D5200_Gff4_TemplateView_GetFieldByIndex.cpp
// FUNCTION: 0x004D5200
void *Gff4::TemplateView::GetFieldByIndex(int index)
{
    if (record != 0)
    {
        char *base = (char *)fields;
        if (base != 0)
        {
            int count = GetFieldCount();
            if ((unsigned)index < (unsigned)count)
            {
                return base + index * 12;
            }
        }
    }
    return 0;
}

// From src/Resources/0x004D5230_Gff4_TemplateView_FindFieldById.cpp
// FUNCTION: 0x004D5230
Gff4::Field *Gff4::TemplateView::FindFieldById(unsigned int fieldId)
{
    int lo = (record != 0 && fields != 0) ? -1 : 0;
    if (lo == 0)
        return 0;
    ++lo;
    int hi = GetFieldCount() - 1;
    while (lo <= hi)
    {
        int mid = (hi + lo) / 2;
        unsigned int *p = (unsigned int *)((char *)fields + mid * 12);
        if (imageBase != 0 && imageSize != 0 &&
            (p > (unsigned int *)((char *)imageBase + imageSize) || p <= (unsigned int *)imageBase))
            break;
        if (fieldId == *p)
            return reinterpret_cast<Field *>(p);
        if (fieldId < *p)
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    return 0;
}
