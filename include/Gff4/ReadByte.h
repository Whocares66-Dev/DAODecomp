#pragma once

#include "Gff4/StructReader.h"

inline __declspec(noinline) unsigned char Gff4::ReadByte(const char *base, int fieldOffset)
{
    return base[fieldOffset];
}

inline __declspec(noinline) unsigned char Gff4::StructReader::ReadByte(Field *field, unsigned char *defaultValue) const
{
    if (field)
    {
        char *base = GetQword_0x0().data->Data();
        int offset = dataPtr + field->offset - base;
        return Gff4::ReadByte(base, offset);
    }
    return *defaultValue;
}
