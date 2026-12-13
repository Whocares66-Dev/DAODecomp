#pragma once
#include "Gff4/FileHeader.h"

namespace Gff4
{
// Both the reader and writer locate tables at byte offsets from the image header.
template <class T> inline T *ImageTable(FileHeader *header, unsigned int offset)
{
    return reinterpret_cast<T *>(header->Bytes() + offset);
}
} // namespace Gff4
