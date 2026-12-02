#include "GraphicsStructures/ParticleVertexStandard.h"

// FUNCTION: 0x00550650
void GraphicsStructures::ParticleVertexStandard::SetParticleVertexStandard(const Vector3 &p, const Math::Float4 &uv,
                                                                           unsigned int color)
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
