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
            unsigned int type = static_cast<unsigned short>(field->typeWord);
            char *address = reader.image->Data() + offset;
            return ListReader(address, reader.image, reader.imageSize, type);
        }
    }
    return ListReader(0, 0, 0, ~0u);
}
} // namespace Gff4
