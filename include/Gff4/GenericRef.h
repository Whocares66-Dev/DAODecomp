#pragma once

namespace Gff4
{
struct FileHeader;
class StructReader;
class GenericRef
{
  public:
    StructReader GetStructReader(); // 0x004D53E0

    FileHeader *image;      // +0x0 the GFF image: GetStructReader (0x004D53E0) reads its dataOffset (+0x18)
    unsigned int imageSize; // +0x4
    unsigned int a;         // +0x8
    unsigned int typeIndex; // +0xC
};
} // namespace Gff4
