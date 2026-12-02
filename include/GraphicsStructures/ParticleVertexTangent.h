#pragma once
#include "Math/Vector3.h"
#include "Math/Float4.h"

namespace GraphicsStructures
{
// The tangent-space particle vertex. The quad fill at 0x00550D80 uses a 0x44-byte stride.
struct ParticleVertexTangent
{
    Vector3 position;
    Math::Float4 texcoord;
    unsigned int colour;
    Vector3 normal;
    Vector3 binormal;
    Vector3 tangent;

    void SetParticleVertexTangent(const Vector3 &pos, const Math::Float4 &uv, unsigned int color,
                                  const Vector3 &tangent, const Vector3 &binormal,
                                  const Vector3 &normal); // 0x005506B0
};
typedef char ParticleVertexTangent_size[sizeof(ParticleVertexTangent) == 0x44 ? 1 : -1];
} // namespace GraphicsStructures
