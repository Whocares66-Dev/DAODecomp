#pragma once

#include "Gff4/StructReader.h"

inline __declspec(noinline) unsigned char Gff4::ReadByte(const char *base, int fieldOffset)
{
    return base[fieldOffset];
}

inline __declspec(noinline) unsigned char Gff4::StructReader::ReadByte(Field *field, unsigned char *defaultValue)
{
    if (field)
    {
        ImageView view;
        char *base = GetQword_0x0(&view)->data->Data();
        int offset = dataPtr + field->offset - base;
        return Gff4::ReadByte(base, offset);
    }
    return *defaultValue;
}
