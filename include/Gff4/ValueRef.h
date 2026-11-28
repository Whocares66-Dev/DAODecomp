#pragma once

namespace Gff4
{
struct Vector4
{
    float x, y, z, w;
    Vector4(const Vector4 &o) : x(o.x), y(o.y), z(o.z), w(o.w)
    {
    }
};
} // namespace Gff4

namespace Gff4
{
struct ValueBlock;
class ValueRef
{
  public:
    float ReadFloat();
    Vector4 ReadVector4();
    unsigned int ReadDword();
    void *ReadString(void *outWString);
    ValueBlock *block; // +0x0
    int unk4;          // +0x4 own, 4 files; also: ? length (used, 1 files)
    int offset;        // +0x8 own, 3 files; also: unsigned int offset (own, 1 files)
};
} // namespace Gff4
