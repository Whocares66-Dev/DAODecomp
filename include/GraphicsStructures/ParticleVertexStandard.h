#pragma once
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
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

    // 0x00550650. Inline: FillQuadsStandardVertex expands it, the ribbon's Fill (0x005850E0 / 0x00585940, its only
    // callers) calls the out-of-line copy and hoists the constant texture coordinates of its four temporaries out
    // of its loop, which needs this body.
    void SetParticleVertexStandard(const Vector3f &p, const Math::Vector4f &uv, unsigned int color)
    {
        float z = p.z;
        float y = p.y;
        position.x = p.x;
        position.y = y;
        position.z = z;
        float w = uv.w;
        float v = uv.z;
        float t = uv.y;
        texcoord.x = uv.x;
        colour = color;
        texcoord.y = t;
        texcoord.z = v;
        texcoord.w = w;
    }
};
} // namespace GraphicsStructures
