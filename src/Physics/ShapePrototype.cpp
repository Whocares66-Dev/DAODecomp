#include "ECBase/ECString.h"
#include "VC8StringOperations.h"
#include "Physics/ShapePrototype.h"

__forceinline void CopyMatrix(Math::Matrix4x4f *d, const Math::Matrix4x4f *s)
{
    d->row[0] = s->row[0];
    d->row[1] = s->row[1];
    d->row[2] = s->row[2];
    d->row[3] = s->row[3];
}

// From src/Physics/0x0052D160_Physics_ShapePrototype_ShapePrototype.cpp
// FUNCTION: 0x0052D160
Physics::ShapePrototype::ShapePrototype(int kind, const Vec4f &position, const Vec4f &rotation)
    : kind(kind), v30(position), v40(rotation), b70(true), b71(false)
{
    volume = 0.0f;
    collisionMask = ~0u;
    collisionGroup = 0;
    allowEmitterSpawn = true;
}

// From src/Physics/0x0052D250_Physics_ShapePrototype_ShapePrototype.cpp
// FUNCTION: 0x0052D250
Physics::ShapePrototype::~ShapePrototype()
{
}

// From src/Physics/0x008323E0_Physics_ShapePrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x008323E0
void Physics::ShapePrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = 0xe0;
    *other = 0;
}
