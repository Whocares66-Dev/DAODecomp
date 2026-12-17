#pragma once

#include "Gff4/StructReader.h"

template <class T> T Gff4::StructReader::ReadByte(Field *field, T *defaultValue) const
{
    if (field)
    {
        char *base = GetQword_0x0().data->Data();
        int offset = dataPtr + field->offset - base;
        return Gff4::ReadByte(base, offset);
    }
    return *defaultValue;
}
