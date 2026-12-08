#pragma once
#include "Math/Vector4f.h"

namespace ECBase
{
class ECString;
}

namespace Gff4
{
struct FileHeader;
class ValueRef
{
  public:
    float ReadFloat();
    // 16-aligned: LoadFBEffectFromGFF 0x00457DF0 aligns its frame for the result
    Math::Vector4f ReadVector4();
    unsigned int ReadDword();
    ECBase::ECString ReadString();
    FileHeader *image; // +0x0 the GFF image the field lives in (dataOffset at +0x18)
    int imageSize;     // +0x4 image byte size (also field list count in StructReader::ReadList)
    int offset;        // +0x8
    unsigned int type; // +0xC the field's type word (StructReader::GetValueRefById 0x00455CF0 writes it)
};
} // namespace Gff4
