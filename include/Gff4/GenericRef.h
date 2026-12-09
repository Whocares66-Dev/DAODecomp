#pragma once
// Drafted by tools/gen_headers.py for Gff4::GenericRef: verify and fix; every
// line is from what matched files prove. sizeof 0x10 (structs.csv / matched
// files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
#include <string>

namespace ECBase
{
class ECString;
}

namespace Gff4
{
struct FileHeader;
class GenericRef
{
  public:
    StructReader *GetStructReader(StructReader *out); // 0x004D53E0

    FileHeader *image;      // +0x0 the GFF image: GetStructReader (0x004D53E0) reads its dataOffset (+0x18)
    unsigned int imageSize; // +0x4
    unsigned int a;         // +0x8
    unsigned int typeIndex; // +0xC
};
} // namespace Gff4
