#include "VC8StringOperations.h"
#include "Physics/JointPrototype.h"
#include <xmmintrin.h>
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include <limits>

namespace Physics
{
static const float s_infinity = std::numeric_limits<float>::infinity();
}

// From src/Physics/0x005AF1F0_Physics_JointPrototype_JointPrototype.cpp
// FUNCTION: 0x005AF1F0
Physics::JointPrototype::~JointPrototype()
{
}

// The compiler's scalar deleting destructor, emitted with the vftable in this
// file.
// FUNCTION: 0x005AF250 Physics::JointPrototype::`scalar deleting destructor'

// FUNCTION: 0x005AF290
void Physics::JointPrototype::GetMemoryFootprint(int *size, int *second)
{
    *size = sizeof(*this);
    *second = 0;
}

namespace Physics
{
// FUNCTION: 0x00832170
JointPrototype::JointPrototype() : maxForce(s_infinity), maxTorque(s_infinity), collisionEnabled(true)
{
    localAxisA = localAxisB = JointVec3(1.0f, 0.0f, 0.0f);
    localNormalA = localNormalB = JointVec3(0.0f, 0.0f, 1.0f);
    localAnchorA = localAnchorB = JointVec3(0.0f, 0.0f, 0.0f);
}
} // namespace Physics

namespace Physics
{
// FUNCTION: 0x00832270
JointPrototype::JointPrototype(const ECBase::ECString &n)
    : maxForce(s_infinity), maxTorque(s_infinity), collisionEnabled(true), name(n)
{
    localAxisA = localAxisB = JointVec3(1.0f, 0.0f, 0.0f);
    localNormalA = localNormalB = JointVec3(0.0f, 0.0f, 1.0f);
    localAnchorA = localAnchorB = JointVec3(0.0f, 0.0f, 0.0f);
}
} // namespace Physics

// From src/Physics/0x00832C70_Physics_JointPrototype_CopyCommonFieldsTo.cpp
// FUNCTION: 0x00832C70
void Physics::JointPrototype::CopyCommonFieldsTo(void *dest)
{
    char *s = (char *)this;
    char *d = (char *)dest;
    *(__m128 *)(d + 0x10) = *(__m128 *)(s + 0x10);
    *(__m128 *)(d + 0x20) = *(__m128 *)(s + 0x20);
    *(__m128 *)(d + 0x30) = *(__m128 *)(s + 0x30);
    *(__m128 *)(d + 0x40) = *(__m128 *)(s + 0x40);
    *(__m128 *)(d + 0x50) = *(__m128 *)(s + 0x50);
    *(__m128 *)(d + 0x60) = *(__m128 *)(s + 0x60);
    *(float *)(d + 0x70) = *(float *)(s + 0x70);
    *(float *)(d + 0x74) = *(float *)(s + 0x74);
    *(unsigned char *)(d + 0x78) = *(unsigned char *)(s + 0x78);
    ((ECBase::ECString *)(d + 0x7c))->operator=(*(ECBase::ECString *)(s + 0x7c));
}
