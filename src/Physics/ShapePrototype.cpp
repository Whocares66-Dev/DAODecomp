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

// From src/Physics/0x008323E0_Physics_ShapePrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x008323E0
void Physics::ShapePrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = 0xe0;
    *other = 0;
}
