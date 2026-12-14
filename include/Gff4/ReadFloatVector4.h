#pragma once

#include "Gff4/StructReader.h"

namespace Gff4
{
template <class V> V __cdecl CopyFloatVector4At(const char *data, int offset)
{
    const float *src = reinterpret_cast<const float *>(data + offset);
    return V(src[0], src[1], src[2], src[3]);
}

template <class V> V StructReader::ReadFloatVector4(Field *field, const V &defaultValue)
{
    if (field != 0)
    {
        FileHeader *image = GetQword_0x0().data;
        char *data = image->Data();
        int offset = field->offset + (dataPtr - data);
        return CopyFloatVector4At<V>(data, offset);
    }
    return defaultValue;
}
} // namespace Gff4
