#include "GraphicsStructures/ParticleVertexTangent.h"

// FUNCTION: 0x005506B0
void GraphicsStructures::ParticleVertexTangent::SetParticleVertexTangent(const Vector3 &pos, const Math::Float4 &uv,
                                                                         unsigned int color, const Vector3 &tangent,
                                                                         const Vector3 &binormal, const Vector3 &normal)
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
