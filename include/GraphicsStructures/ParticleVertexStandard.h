#pragma once
#include "Math/Vector3.h"
#include "Math/Float4.h"

namespace GraphicsStructures
{
// The standard ribbon vertex (inferred name). GetVertexDeclaration 0x00550160
// specifies FLOAT3 POSITION, FLOAT4 TEXCOORD, D3DCOLOR in this order.
struct ParticleVertexStandard
{
    Vector3 position;
    Math::Float4 texcoord;
    unsigned int colour;

    void SetParticleVertexStandard(const Vector3 &p, const Math::Float4 &uv,
                                   unsigned int color); // 0x00550650
};
typedef char ParticleVertexStandard_size[sizeof(ParticleVertexStandard) == 0x20 ? 1 : -1];
} // namespace GraphicsStructures
