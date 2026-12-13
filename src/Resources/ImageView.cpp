// The original translation unit of the object 0x004D50E0..0x004D5530 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "Gff4/Field.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/Template.h"
#include "Gff4/TemplateView.h"
#include <string.h>

// FUNCTION: 0x004D50E0
Gff4::StructReader::StructReader(FileHeader *base, unsigned int size, unsigned int type, char *data)
    : image(base), imageSize(size), typeIndex(type), dataPtr(data)
{
    if (!ImageView::ContainsAddress(base, size, dataPtr))
    {
        image = 0;
        imageSize = 0;
        dataPtr = 0;
    }
}

// FUNCTION: 0x004D5120
Gff4::GenericRef Gff4::ListReader::GetGenericRef(unsigned int index)
{
    GenericRef ref;
    ref.image = image;
    ref.imageSize = imageSize;
    ref.a = StructReader::ListPointer::EntriesAt<unsigned int>(static_cast<char *>(base), 0)[index];
    ref.typeIndex = elementType;
    return ref;
}

// FUNCTION: 0x004D5150
bool Gff4::operator==(const TemplateHeader &a, const TemplateHeader &b)
{
    return (a.structSize == b.structSize) & (a.fieldOffset == b.fieldOffset) & (a.fieldCount == b.fieldCount) &
           (a.templateId == b.templateId);
}

// FUNCTION: 0x004D5190
bool Gff4::operator==(const Field &a, const Field &b)
{
    return (a.offset == b.offset) & (a.typeWord == b.typeWord) & (a.label == b.label);
}

// FUNCTION: 0x004D51D0
int Gff4::TemplateView::GetLabel()
{
    if (record != 0)
        return record->templateId;
    return -1;
}

// FUNCTION: 0x004D51E0
int Gff4::TemplateView::GetFieldCount() const
{
    if (record != 0)
    {
        return record->fieldCount;
    }
    return 0;
}

// FUNCTION: 0x004D51F0
int Gff4::TemplateView::GetStructSize()
{
    if (record != 0)
    {
        return record->structSize;
    }
    return 0;
}

// FUNCTION: 0x004D5200
Gff4::Field *Gff4::TemplateView::GetFieldByIndex(int index)
{
    if (!record || !fields)
        return 0;
    const unsigned int count = GetFieldCount();
    if (index < count)
        return fields + index;
    return 0;
}

// FUNCTION: 0x004D5230
Gff4::Field *Gff4::TemplateView::FindFieldById(unsigned int fieldId)
{
    bool valid = record != 0 && fields != 0;
    if (!valid)
        return 0;
    int lo = 0;
    int hi = GetFieldCount() - 1;
    while (lo <= hi)
    {
        int mid = (hi + lo) / 2;
        Field *p = fields + mid;
        void *address = p;
        if (imageBase && imageSize && (address > imageBase + imageSize || address <= imageBase))
            break;
        if (fieldId == p->label)
            return p;
        if (fieldId < p->label)
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    return 0;
}

// FUNCTION: 0x004D52B0
unsigned int *Gff4::StructReader::GetFieldTypeWord(unsigned int *out, Field *field)
{
    if ((field->typeWord & 0xffff) == 0xffff)
    {
        memcpy(out, dataPtr + field->offset, sizeof(*out));
    }
    else
    {
        *out = field->typeWord;
    }
    return out;
}

// FUNCTION: 0x004D52E0
unsigned int Gff4::StructReader::GetFieldRawDword(Field *field)
{
    unsigned int value;
    // A generic field stores its type word immediately before the value.
    if ((field->typeWord & 0xffff) == 0xffff)
    {
        memcpy(&value, dataPtr + field->offset + sizeof(unsigned int), sizeof(value));
        return value;
    }
    memcpy(&value, dataPtr + field->offset, sizeof(value));
    return value;
}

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
    res.typeIndex = field->typeWord & 0xffff;
    res.dataPtr = dataPtr + field->offset;
    if (!ImageView::ContainsAddress(res.image, res.imageSize, res.dataPtr))
    {
        res.image = 0;
        res.imageSize = 0;
        res.dataPtr = 0;
    }
    return res;
}

// FUNCTION: 0x004D5360
Gff4::StructReader *Gff4::ImageView::GetRootStructReader(StructReader *out) const
{
    FileHeader *header = data;
    unsigned int len = size;
    char *root = header->Data();
    out->imageSize = len;
    out->image = header;
    out->typeIndex = 0;
    out->dataPtr = root;
    if (ContainsAddress(header, len, root))
        return out;
    out->image = 0;
    out->imageSize = 0;
    out->dataPtr = 0;
    return out;
}

// Template and field tables both use offsets from the start of the GFF4 image.
template <class T> static inline T *ImageTable(Gff4::FileHeader *header, unsigned int offset)
{
    return reinterpret_cast<T *>(header->Bytes() + offset);
}

// FUNCTION: 0x004D53A0
Gff4::TemplateView *Gff4::ImageView::GetTemplateView(TemplateView *out, unsigned int index) const
{
    // The template records immediately follow the fixed file header.
    TemplateRecord *record = ImageTable<TemplateRecord>(data, sizeof(FileHeader)) + index;
    Field *fields = 0;
    if (record)
        fields = ImageTable<Field>(data, record->fieldOffset);
    out->Init(data->Bytes(), size, record, fields);
    return out;
}

// FUNCTION: 0x004D53E0
Gff4::StructReader *Gff4::GenericRef::GetStructReader(StructReader *out)
{
    unsigned int offset = a;
    if (offset != 0xffffffff)
    {
        FileHeader *header = image;
        unsigned int length = imageSize;
        out->typeIndex = typeIndex;
        unsigned int imageOffset = header->dataOffset + offset;
        out->imageSize = length;
        char *target = header->Bytes() + imageOffset;
        out->image = header;
        out->dataPtr = target;
        if (!ImageView::ContainsAddress(header, length, target))
        {
            out->dataPtr = 0;
            out->imageSize = 0;
            out->image = 0;
        }
    }
    else
    {
        out->image = 0;
        out->imageSize = 0;
        out->typeIndex = 0;
        out->dataPtr = 0;
    }
    return out;
}

// FUNCTION: 0x004D5440
Gff4::TemplateView *Gff4::ListReader::GetElementTemplateView(TemplateView *out)
{
    ImageView view(image, imageSize);
    view.GetTemplateView(out, elementType);
    return out;
}

// FUNCTION: 0x004D5470
Gff4::StructReader Gff4::ListReader::GetStructElement(unsigned int index)
{
    TemplateView buf;
    unsigned int stride = GetElementTemplateView(&buf)->GetStructSize();
    char *entry = StructReader::ListPointer::EntriesAt<char>(static_cast<char *>(base), 0) + stride * index;
    return StructReader(imageSize, elementType, image, entry);
}

// FUNCTION: 0x004D54D0
Gff4::TemplateView *Gff4::StructReader::GetTemplateView(TemplateView *out)
{
    ImageView view;
    GetQword_0x0(&view)->GetTemplateView(out, typeIndex);
    return out;
}

// FUNCTION: 0x004D5500
bool Gff4::StructReader::HasField(unsigned int fieldId)
{
    TemplateView buf;
    return GetTemplateView(&buf)->FindFieldById(fieldId) != 0;
}
