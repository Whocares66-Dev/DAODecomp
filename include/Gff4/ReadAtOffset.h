#pragma once

#include "Gff4/Block.h"

namespace Data
{
// The caller resolves the block and supplies the byte offset of a value of type T.
template <class T> inline T ReadAtOffset(const Gff4::Block *block, unsigned int offset)
{
    return *reinterpret_cast<const T *>(block->data + offset);
}
} // namespace Data
