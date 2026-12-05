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

    inline __declspec(noinline) void SetParticleVertexTangent(const Vector3 &pos, const Math::Float4 &uv,
                                                              unsigned int color, const Vector3 &tangent,
                                                              const Vector3 &binormal,
                                                              const Vector3 &normal) // 0x005506B0
    {
        float z = pos.z;
        float y = pos.y;
        float x = pos.x;
        this->position.x = x;
        this->position.y = y;
        this->position.z = z;

        float w = uv.w;
        float uz = uv.z;
        float uy = uv.y;
        float ux = uv.x;
        this->texcoord.x = ux;
        this->colour = color;
        this->texcoord.y = uy;
        this->texcoord.z = uz;
        this->texcoord.w = w;

        float nz = normal.z;
        float ny = normal.y;
        float nx = normal.x;
        this->normal.x = nx;
        this->normal.y = ny;
        this->normal.z = nz;

        float bz = binormal.z;
        float by = binormal.y;
        float bx = binormal.x;
        this->binormal.x = bx;
        this->binormal.y = by;
        this->binormal.z = bz;

        float tz = tangent.z;
        float ty = tangent.y;
        float tx = tangent.x;
        this->tangent.x = tx;
        this->tangent.y = ty;
        this->tangent.z = tz;
    }
};
typedef char ParticleVertexTangent_size[sizeof(ParticleVertexTangent) == 0x44 ? 1 : -1];
} // namespace GraphicsStructures
