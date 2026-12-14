#pragma once

#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include <string.h>

namespace Gff4
{
__forceinline ListReader ReadListField(const StructReader &reader, const Field *field)
{
    if (field)
    {
        const unsigned int fieldOffset = GetFieldOffset(field);
        unsigned int offset;
        memcpy(&offset, fieldOffset + reader.dataPtr, sizeof(offset));
        if (offset != ~0u)
        {
            unsigned int type = field->typeWord & 0xffffu;
            char *base = reader.image->Data();
            char *address = base + offset;
            return ListReader(address, reader.image, reader.imageSize, type);
        }
    }
    return ListReader(0, 0, 0, ~0u);
}

inline unsigned int ReadListOffset(const StructReader &reader, const Field *field)
{
    unsigned int offset;
    memcpy(&offset, GetFieldOffset(field) + reader.dataPtr, sizeof(offset));
    return offset;
}

__forceinline void ReadListField(ListReader &list, const StructReader &reader, const Field *field)
{
    if (field)
    {
        const unsigned int offset = ReadListOffset(reader, field);
        if (offset != ~0u)
        {
            unsigned int type = field->typeWord & 0xffffu;
            FileHeader *image = reader.image;
            const unsigned int size = reader.imageSize;
            list.base = image->Data() + offset;
            list.image = image;
            list.imageSize = size;
            list.elementType = type;
            return;
        }
    }
    list.base = 0;
    list.image = 0;
    list.imageSize = 0;
    list.elementType = ~0u;
}

inline ListReader *StructReader::ReadList(ListReader *out, Field *field) const
{
    ReadListField(*out, *this, field);
    return out;
}
} // namespace Gff4
