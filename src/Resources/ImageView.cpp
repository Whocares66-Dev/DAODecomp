// The original translation unit of the object 0x004D50E0..0x004D5530 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "Gff4/StructReader.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include <intrin.h>
#include "Gff4/TemplateView.h"
#include "Gff4/Template.h"
#include "Gff4/File.h"
#include "Gff4/GenericRef.h"

namespace Gff4
{
} // namespace Gff4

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

// From src/Resources/0x004D52B0_Gff4_StructReader_GetFieldTypeWord.cpp
// FUNCTION: 0x004D52B0
unsigned int *Gff4::StructReader::GetFieldTypeWord(unsigned int *out, Field *field)
{
    unsigned int *o = out;
    Field *f = field;
    unsigned int v = f->typeWord;
    unsigned int lo = v & 0xffff;
    if (lo == 0xffff)
    {
        v = *(unsigned int *)(dataPtr + f->offset);
    }
    _ReadWriteBarrier();
    *o = v;
    return o;
}

// From src/Resources/0x004D52E0_Gff4_StructReader_GetFieldRawDword.cpp
// FUNCTION: 0x004D52E0
unsigned int Gff4::StructReader::GetFieldRawDword(Field *field)
{
    unsigned int idx = static_cast<unsigned short>(field->typeWord);
    _ReadWriteBarrier();
    if (idx == 0xffff)
    {
        return *(unsigned int *)(dataPtr + field->offset + 4);
    }
    return *(unsigned int *)(dataPtr + field->offset);
}

// From src/Resources/0x004D5310_Gff4_StructReader_GetStructField.cpp
// FUNCTION: 0x004D5310
Gff4::StructReader Gff4::StructReader::GetStructField(Field *field)
{
    StructReader res;
    if (field == 0)
    {
        res.image = 0;
        res.imageSize = 0;
        res.dataPtr = 0;
        return res;
    }
    res.image = image;
    res.imageSize = imageSize;
    res.typeIndex = static_cast<unsigned short>(field->typeWord);
    res.dataPtr = dataPtr + field->offset;
    if (res.dataPtr > (char *)res.image + res.imageSize || res.dataPtr <= (char *)res.image)
    {
        res.image = 0;
        res.imageSize = 0;
        res.dataPtr = 0;
    }
    return res;
}

// From src/Resources/0x004D5360_Gff4_ImageView_GetRootStructReader.cpp
// FUNCTION: 0x004D5360
Gff4::StructReader *Gff4::ImageView::GetRootStructReader(void *out)
{
    unsigned int base = reinterpret_cast<unsigned int>(data);
    unsigned int len = size;
    unsigned int end = *(unsigned int *)(base + 0x18) + base;
    StructReader *o = static_cast<StructReader *>(out);
    o->imageSize = len;
    o->image = (ImageHeader *)base;
    o->typeIndex = 0;
    o->dataPtr = (char *)end;
    if (end <= base + len)
    {
        if (end > base)
        {
            return o;
        }
    }
    o->image = 0;
    o->imageSize = 0;
    o->dataPtr = 0;
    return o;
}

// From src/Resources/0x004D53A0_Gff4_ImageView_GetTemplateView.cpp
// FUNCTION: 0x004D53A0
Gff4::TemplateView *Gff4::ImageView::GetTemplateView(void *out, unsigned int index)
{
    unsigned int base = reinterpret_cast<unsigned int>(data);
    unsigned int p = base + (index << 4) + 0x1c;
    unsigned int e = 0;
    if (p != 0)
    {
        e = ((unsigned int *)p)[2] + base;
    }
    TemplateView *view = static_cast<TemplateView *>(out);
    view->Init(base, size, p, e);
    return view;
}

// FUNCTION: 0x004D53E0
unsigned int *Gff4::GenericRef::GetStructReader(unsigned int *out)
{
    int size = a;
    if (size != -1)
    {
        const FileHeader *header = (const FileHeader *)block;
        unsigned int lo = imageSize;
        out[2] = typeIndex;
        unsigned int end = (unsigned int)(header->dataOffset + size);
        out[1] = lo;
        end += (unsigned int)header;
        out[0] = (unsigned int)header;
        out[3] = end;
        lo += (unsigned int)header;
        if ((end > lo) || (end <= (unsigned int)header))
        {
            volatile unsigned int *v = out;
            v[3] = 0;
            v[1] = 0;
            v[0] = 0;
        }
    }
    else
    {
        volatile unsigned int *v = out;
        v[2] = 0;
        v[3] = 0;
        v[1] = 0;
        v[0] = 0;
    }
    return out;
}

// From src/Resources/0x004D5440_Gff4_ListReader_GetElementTemplateView.cpp
// FUNCTION: 0x004D5440
Gff4::TemplateView *Gff4::ListReader::GetElementTemplateView(void *out)
{
    Gff4::ImageView view;
    view.data = reinterpret_cast<void *>(imageAddress);
    view.size = imageSize;
    view.GetTemplateView(out, elementType);
    return static_cast<TemplateView *>(out);
}

// From src/Resources/0x004D5470_Gff4_ListReader_GetStructElement.cpp
// FUNCTION: 0x004D5470
Gff4::StructReader Gff4::ListReader::GetStructElement(unsigned int index)
{
    TemplateView buf;
    int size = GetElementTemplateView(&buf)->GetStructSize();
    return StructReader(imageSize, elementType, imageAddress, size * index + 4 + listAddress);
}

// From src/Resources/0x004D54D0_Gff4_StructReader_GetTemplateView.cpp
// FUNCTION: 0x004D54D0
Gff4::TemplateView *Gff4::StructReader::GetTemplateView(void *out)
{
    struct Q
    {
        int lo, hi;
    } q;
    ((ImageView *)GetQword_0x0((unsigned int *)&q))->GetTemplateView(out, typeIndex);
    return static_cast<TemplateView *>(out);
}

// From src/Resources/0x004D5500_Gff4_StructReader_HasField.cpp
// FUNCTION: 0x004D5500
bool Gff4::StructReader::HasField(unsigned int fieldId)
{
    Gff4::TemplateView buf;
    Field *field = GetTemplateView(&buf)->FindFieldById(fieldId);
    return field != 0;
}
