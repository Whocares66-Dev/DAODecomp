#include <vector>
#include "Endian.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"

// The bit vector constructs its word storage out of line at 0x00A2B430.
template __declspec(noinline) std::vector<unsigned int>::vector(size_type, const unsigned int &);

namespace Gff4
{
unsigned int __cdecl GetPrimitiveSize(unsigned int type);
void __cdecl SwapPrimitiveArray(unsigned int type, void *data, int count);
void __cdecl SwapStructEndian(ImageView image, TypeWord type, unsigned int offset, std::vector<bool> &visited);
void SwapImageEndian(void *image, unsigned int size);
} // namespace Gff4

namespace
{
inline unsigned int *FieldAt(const Gff4::ImageView &image, unsigned int offset)
{
    return reinterpret_cast<unsigned int *>(static_cast<char *>(image.data) +
                                            static_cast<Gff4::ImageHeader *>(image.data)->dataBase + offset);
}
inline unsigned int *DataAt(const Gff4::ImageView &image, unsigned int offset)
{
    int dataBase = static_cast<Gff4::ImageHeader *>(image.data)->dataBase;
    return reinterpret_cast<unsigned int *>(static_cast<char *>(image.data) + dataBase + offset);
}
} // namespace

// FUNCTION: 0x00A2B020
void __cdecl Gff4::SwapStructEndian(ImageView image, TypeWord type, unsigned int offset, std::vector<bool> &visited)
{
    if (visited[offset])
        return;

    unsigned int *field = FieldAt(image, offset);
    unsigned int target;

    if (static_cast<bool>((type.value >> 31) & 1))
    {
        target = *field;
        TypeWord elementType(type.value & 0x7fffffff);
        Endian::SwapUInt32Array(field, 1);
        if (target != 0xffffffff)
        {
            unsigned int *list = DataAt(image, target);
            unsigned int count = *list;
            if (visited[target])
                return;
            Endian::SwapUInt32Array(list, 1);
            visited[target] = true;

            if (static_cast<bool>((elementType.value >> 29) & 1))
            {
                if ((elementType.value & 0xffff) == 0xffff)
                {
                    for (unsigned int i = 0; i < count; ++i)
                        SwapStructEndian(image, elementType, target + 4 + i * 8, visited);
                }
                else
                {
                    for (unsigned int i = 0; i < count; ++i)
                        SwapStructEndian(image, elementType, target + 4 + i * 4, visited);
                }
            }
            else if (static_cast<bool>((elementType.value >> 30) & 1))
            {
                unsigned int index = elementType.value & 0xffff;
                TemplateView layout;
                unsigned int stride =
                    static_cast<TemplateView *>(image.GetTemplateView(&layout, index))->GetStructSize();
                for (unsigned int i = 0; i < count; ++i)
                    SwapStructEndian(image, elementType, target + 4 + i * stride, visited);
            }
            else
            {
                unsigned int size = GetPrimitiveSize(elementType.value);
                if (size > 1)
                {
                    for (unsigned int i = 0; i < count; ++i)
                        SwapStructEndian(image, elementType, target + 4 + i * size, visited);
                }
            }
        }
    }
    else if (static_cast<bool>((type.value >> 29) & 1))
    {
        TypeWord targetType(type);
        unsigned int *value;
        unsigned int valueOffset;
        if ((type.value & 0xffff) == 0xffff)
        {
            targetType.value = *field;
            value = field + 1;
            valueOffset = offset + 4;
            Endian::SwapUInt32Array(field, 1);
        }
        else
        {
            valueOffset = offset;
            targetType.value &= 0xdfffffff;
            value = field;
        }
        if (!static_cast<bool>((targetType.value >> 30) & 1) && (targetType.value & 0xffff) == 0xe)
        {
            SwapStructEndian(image, TypeWord(0xe), valueOffset, visited);
        }
        else
        {
            unsigned int targetOffset = *value;
            Endian::SwapUInt32Array(value, 1);
            if (targetOffset != 0xffffffff)
                SwapStructEndian(image, targetType, targetOffset, visited);
        }
    }
    else if (static_cast<bool>((type.value >> 30) & 1))
    {
        StructReader reader(image.data, image.size, type.value & 0xffff, field);
        TemplateView layout = reader.GetTemplateView();
        for (unsigned int i = 0; i < static_cast<unsigned int>(layout.GetFieldCount()); ++i)
        {
            Field *member = static_cast<Field *>(layout.GetFieldByIndex(i));
            unsigned int memberOffset = member->offset + offset;
            SwapStructEndian(image, TypeWord(member->typeWord), memberOffset, visited);
        }
    }
    else if ((type.value & 0xffff) == 0xe)
    {
        target = *field;
        Endian::SwapUInt32Array(field, 1);
        if (target != 0xffffffff && !visited[target])
        {
            unsigned int *text = DataAt(image, target);
            Endian::SwapUInt16Array(text + 1, *text);
            Endian::SwapUInt32Array(text, 1);
            visited[target] = true;
        }
    }
    else if ((type.value & 0xffff) == 0x11)
    {
        Endian::SwapUInt32Array(field, 1);
        if (field[1] != 0)
            SwapStructEndian(image, TypeWord(0xe), offset + 4, visited);
    }
    else if (GetPrimitiveSize(type.value) > 1)
    {
        SwapPrimitiveArray(type.value, field, 1);
    }

    visited[offset] = true;
}

// FUNCTION: 0x00A2B900
void Gff4::SwapImageEndian(void *image, unsigned int size)
{
    ImageView view(image, size);
    int dataBase = static_cast<ImageHeader *>(view.data)->dataBase;
    unsigned int dataSize = view.size - dataBase;
    std::vector<bool> visited(dataSize);
    SwapStructEndian(view, TypeWord(0x40000000), 0, visited);

    ImageHeader *header = static_cast<ImageHeader *>(view.data);
    for (unsigned int templateIndex = 0; templateIndex < header->words[5]; ++templateIndex)
    {
        TemplateView layout;
        view.GetTemplateView(&layout, templateIndex);
        for (unsigned int fieldIndex = 0; fieldIndex < static_cast<unsigned int>(layout.GetFieldCount()); ++fieldIndex)
        {
            static_cast<Field *>(layout.GetFieldByIndex(fieldIndex))->SwapEndian();
        }

        TemplateRecord *record = layout.record;
        Endian::SwapUInt32(&record->fieldCount);
        Endian::SwapUInt32(&record->fieldOffset);
        Endian::SwapUInt32(&record->structSize);
    }

    Endian::SwapUInt32(&header->words[5]);
    Endian::SwapUInt32(&header->dataBase);
}
