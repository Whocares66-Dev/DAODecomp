#pragma once

namespace Umbra
{
// OcclusionQuery::getVertices supplies XYZ triples with a 12-byte stride (0x00877640).
class Vector3
{
  public:
    float x, y, z;
};

// Commander::getLine3D fills all four color components (0x0045CF56).
class Vector4
{
  public:
    Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w)
    {
    }
    float x, y, z, w;
};
} // namespace Umbra
