#include "Physics/CapsuleShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"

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
    __declspec(align(16)) Math::Vec4a pose;
    pose.x = pos[0];
    pose.y = pos[1];
    pose.z = pos[2];
    pose.w = 1.0f;
    shape->SetPose(reinterpret_cast<const IntVec4&>(pose), *reinterpret_cast<const Math::Vec4a*>(flag));
    RigidBodyPrototype* body = new RigidBodyPrototype();
    reinterpret_cast<Eclipse::IGraphicsInternal*>(body)->RegisterObject(shape);
    return reinterpret_cast<Eclipse::IGraphicsInternal*>(body);
}
