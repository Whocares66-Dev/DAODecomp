// The original translation unit of the object 0x0052D120..0x0052D530 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <new>
#include "GraphicsStructures/SpeedTreeWorld.h"
#include "CSpeedTreeRT.h"
#include "Math/Vector4f.h"

// Storage stays with the caller if construction throws. VC8 otherwise emits
// an unwind handler for the standard placement delete.

namespace
{
enum InPlace
{
    inPlace
};

} // namespace

__forceinline void *operator new(size_t, void *storage, InPlace) throw()
{
    return storage;
}

float g_debugSpeedTreeWorldTime;

#include "Physics/ISimulatable.h"

void operator delete(void *) throw();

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

#include "Physics/BoxShapePrototype.h"

struct Vec3T
{
    float x, y, z;
    int w;
    Vec3T(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    float *p()
    {
        return &x;
    }
};

#include "Physics/CapsuleShapePrototype.h"
#include "Quaternion.h" // verified class header (tools/adopt.py)

class Axis3
{
  public:
    float x, y, z, w;
    Axis3(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    __forceinline operator const float *() const
    {
        return &x;
    }
};

class __declspec(align(16)) AlignedQuaternion : public Quaternion
{
};

#include "Physics/SphereShapePrototype.h"

namespace GraphicsStructures
{
// FUNCTION: 0x0052D500 Graphics::IWindWorld::~IWindWorld
// FUNCTION: 0x0052D060
void *SpeedTreeWorld::GetWindByFraction(void *position, float fraction)
{
    if (windWorld != 0)
    {
        unsigned n = windWorld->GetParam();
        if (n > 0)
        {
            double d = fraction - 0.00001f;
            float f = (float)n;
            unsigned t = (unsigned)(f * d);
            return windWorld->GetWindInstance(t);
        }
    }
    return 0;
}

} // namespace GraphicsStructures

// From src/Physics/0x0052D120_Physics_ISimulatable_ISimulatable.cpp
// FUNCTION: 0x0052D120 Physics::ISimulatable::~ISimulatable

// From src/Physics/0x0052D130_Physics_ISimulatable_scalardeletingdestructor.cpp
// FUNCTION: 0x0052D130
Physics::ISimulatable *Physics::ISimulatable::DeletingDestructor(unsigned char flags)
{
    this->ISimulatable::~ISimulatable();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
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

// From src/Physics/0x0052D2E0_Physics_BoxShapePrototype_BoxShapePrototype.cpp
// FUNCTION: 0x0052D2E0
Physics::BoxShapePrototype::BoxShapePrototype(float *src)
    : Physics::ShapePrototype(2, Vec4f(0.0f, 0.0f, 0.0f, 1.0f), Vec4f(0.0f, 0.0f, 0.0f, 1.0f))
{
    unkE0 = src[0];
    unkE4 = src[1];
    unkE8 = src[2];
}

// From
// src/Physics/0x0052D380_Physics_CapsuleShapePrototype_CapsuleShapePrototype.cpp
// FUNCTION: 0x0052D380
Physics::CapsuleShapePrototype::CapsuleShapePrototype(float radius, float height)
    : ShapePrototype(3, Vec4f(0.0f, 0.0f, height * 0.5 + radius, 1.0f),
                     *reinterpret_cast<const Vec4f *>(
                         AlignedQuaternion().FromAxisAngle(Axis3(1.0f, 0.0f, 0.0f), s_capsuleAxisRotation)))
{
    this->radius = radius;
    this->height = height;
}

// From
// src/Physics/0x0052D430_Physics_SphereShapePrototype_SphereShapePrototype.cpp
// FUNCTION: 0x0052D430
Physics::SphereShapePrototype::SphereShapePrototype(float r)
    : Physics::ShapePrototype(1, Vec4f(0.0f, 0.0f, 0.0f, 1.0f), Vec4f(0.0f, 0.0f, 0.0f, 1.0f))
{
    this->radius = r;
}

// From src/Physics/0x0052D490_Physics_BoxShapePrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x0052D490
void Physics::BoxShapePrototype::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0xf0;
    *extra = 0;
}

// From
// src/Physics/0x0052D4B0_Physics_SphereShapePrototype_scalardeletingdestructor.cpp
// FUNCTION: 0x0052D4B0
Physics::SphereShapePrototype *Physics::SphereShapePrototype::ScalarDelete(unsigned int flags)
{
    this->SphereShapePrototype::~SphereShapePrototype();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
