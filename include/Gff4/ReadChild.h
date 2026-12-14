#pragma once
#include "Gff4/StructReader.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ListPtr.h"
#include <string.h>

namespace Gff4
{
// The first word is the count. The following entries have one type word and one offset word.
inline void ReadChild(const ListPtr &list, const GenericListEntry &entry, StructReader &reader)
{
    GenericRef ref;
    unsigned offset;
    memcpy(&offset, &entry.offset, sizeof(offset));
    ref.image = list.image;
    ref.imageSize = list.imageSize;
    ref.a = offset;
    ref.typeIndex = entry.type;
    ref.GetStructReader(&reader);
}

inline void ReadChild(const ListPtr &list, unsigned index, StructReader &reader)
{
    GenericRef ref;
    const unsigned type = list.list[1 + 2 * index];
    const unsigned offset = list.list[2 + 2 * index];
    const unsigned typeIndex = type & 0xffff;
    ref.image = list.image;
    ref.imageSize = list.imageSize;
    ref.a = offset;
    ref.typeIndex = typeIndex;
    ref.GetStructReader(&reader);
}
} // namespace Gff4
