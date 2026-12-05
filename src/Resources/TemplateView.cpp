// The original translation unit of the object 0x004D50E0..0x004D52B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "Gff4/StructReader.h"
#include "LocString.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/ValueRef.h"
#include <string>
#include <intrin.h>
#include <xmmintrin.h>

typedef std::wstring WideString;

#include "Gff4/TemplateView.h"

namespace Gff4
{
struct StructBuf
{
    int a, b, c, d;
};

ECBase::ECString __cdecl ReadWString(void *base, int fieldOffset);

} // namespace Gff4

#include "Gff4/Template.h"

template <class T> struct VectorLayout
{
    void *unk0;
    T *first;
    T *last;
    T *end;
};

// FUNCTION: 0x004D50E0
Gff4::StructReader::StructReader(void *base, unsigned int size, unsigned int type, void *data)
    : image(static_cast<ImageHeader *>(base)), imageSize(size), typeIndex(type), dataPtr(static_cast<char *>(data))
{
    if (dataPtr > reinterpret_cast<char *>(image) + size || dataPtr <= reinterpret_cast<char *>(image))
    {
        image = 0;
        imageSize = 0;
        dataPtr = 0;
    }
}

void dao_emit_StructReader_comdats(Gff4::StructReader *r, void *out, unsigned int id, const void *vref,
                                   const float *def);

// From src/Resources/0x004D5120_Gff4_ListReader_GetStructReader.cpp
// FUNCTION: 0x004D5120
Gff4::StructReader Gff4::ListReader::GetStructReader(unsigned int index)
{
    return StructReader((int)imageAddress, (int)imageSize, elements[index + 1], (int)elementType);
}

// FUNCTION: 0x004D5150
bool Gff4::operator==(const TemplateHeader &a, const TemplateHeader &b)
{
    return (a.structSize == b.structSize) & (a.fieldOffset == b.fieldOffset) & (a.fieldCount == b.fieldCount) &
           (a.templateId == b.templateId);
}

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
