#pragma once
#include "Math/Vector4f.h"

namespace Gff4
{
struct ValueBlock;
class ValueRef
{
  public:
    float ReadFloat();
    // 16-aligned: LoadFBEffectFromGFF 0x00457DF0 aligns its frame for the result
    Math::Vector4f ReadVector4();
    unsigned int ReadDword();
    void *ReadString(void *outWString);
    ValueBlock *block; // +0x0
    int imageSize;     // +0x4 image byte size (also field list count in StructReader::ReadList)
    int offset;        // +0x8 own, 3 files; also: unsigned int offset (own, 1 files)
    unsigned int type; // +0xC the field's type word (StructReader::GetValueRefById 0x00455CF0 writes it)
};
} // namespace Gff4
