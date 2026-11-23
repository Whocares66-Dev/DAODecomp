#include "Physics/BoxShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"

namespace Eclipse {
class IGraphicsInternal {
public:
    void RegisterObject(unsigned int obj);
};
}

namespace Physics {
class Physics {
public:
    static void* __cdecl MakeBoxBodyPrototype(void* shapeArg, float* position, void* rotation);
};
}

// FUNCTION: 0x0081C130
void* __cdecl Physics::Physics::MakeBoxBodyPrototype(void* shapeArg, float* position, void* rotation)
{
    RigidBodyPrototype* body = 0;
    BoxShapePrototype* shape = new BoxShapePrototype((float*)shapeArg);
    __declspec(align(16)) Math::Vec4a pose;
    pose.x = position[0];
    pose.y = position[1];
    pose.z = position[2];
    pose.w = 1.0f;
    shape->SetPose(*(const IntVec4*)&pose, *(const Math::Vec4a*)rotation);
    body = new RigidBodyPrototype();
    ((Eclipse::IGraphicsInternal*)body)->RegisterObject((unsigned int)shape);
    return body;
}

