#pragma once
#include "Gff4/StructReader.h"

namespace Gff4
{
inline unsigned char ByteById(const StructReader &reader, unsigned id, unsigned char &value)
{
    return reader.ReadByte(FindField(reader, id), &value);
}

inline StructReader StructById(const StructReader &reader, unsigned id)
{
    return reader.GetStructField(FindField(reader, id));
}

inline unsigned int DwordById(const StructReader &reader, unsigned id, unsigned int &value)
{
    return reader.ReadDword(FindField(reader, id), &value);
}

inline const wchar_t *StringPtrById(const StructReader &reader, unsigned id, const wchar_t **fallback)
{
    return reader.ReadStringPtr(FindField(reader, id), fallback);
}
} // namespace Gff4
