// The headers contain overlapping definitions of their dependency types.
#define ShapePrototype RigidBodyShapeBase
#define IMemoryFootprint RigidBodyMemoryFootprint
#include "Physics/RigidBodyPrototype.h"
#undef IMemoryFootprint
#undef ShapePrototype

#define wstring ShapeNameString
#include "Physics/ShapePrototype.h"
#undef wstring

#define Vec4f CapsulePosition
#define IMemoryFootprint CapsuleMemoryFootprint
#define ShapePrototype CapsuleShapeBase
#include "Physics/CapsuleShapePrototype.h"
#undef ShapePrototype
#undef IMemoryFootprint
#undef Vec4f

void* operator_new(unsigned int size);

namespace Eclipse {
class IGraphicsInternal {
public:
    void RegisterObject(void* obj);
};
}

namespace Physics {
class Physics {
public:
    static Eclipse::IGraphicsInternal* MakeCapsuleBody(float radius, float height, float* pos, int flag);
};
}

// FUNCTION: 0x0081C210
Eclipse::IGraphicsInternal* Physics::Physics::MakeCapsuleBody(float radius, float height, float* pos, int flag)
{
    Eclipse::IGraphicsInternal* result = 0;
    CapsuleShapePrototype* shape = new CapsuleShapePrototype(radius, height);
    __declspec(align(16)) Vec4 pose;
    pose.x = pos[0];
    pose.y = pos[1];
    pose.z = pos[2];
    pose.w = 1.0f;
    reinterpret_cast<ShapePrototype*>(shape)->SetPose(reinterpret_cast<const IntVec4&>(pose), *reinterpret_cast<const Vec4*>(flag));
    RigidBodyPrototype* body = new RigidBodyPrototype();
    reinterpret_cast<Eclipse::IGraphicsInternal*>(body)->RegisterObject(shape);
    return reinterpret_cast<Eclipse::IGraphicsInternal*>(body);
}
