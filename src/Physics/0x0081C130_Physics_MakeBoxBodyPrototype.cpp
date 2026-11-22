// Each recovered header carries its own partial declarations of shared types.
// Keep the complete ShapePrototype declaration for SetPose.
#include "Physics/ShapePrototype.h"

#define ShapePrototype BoxShapeBase
#define IMemoryFootprint BoxMemoryFootprint
#define Vec4f BoxVec4f
#include "Physics/BoxShapePrototype.h"
#undef Vec4f
#undef IMemoryFootprint
#undef ShapePrototype

#define ShapePrototype RigidBodyShapeBase
#define IMemoryFootprint RigidBodyMemoryFootprint
#define wstring RigidBodyWideString
#include "Physics/RigidBodyPrototype.h"
#undef wstring
#undef IMemoryFootprint
#undef ShapePrototype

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
    __declspec(align(16)) Vec4 pose;
    pose.x = position[0];
    pose.y = position[1];
    pose.z = position[2];
    pose.w = 1.0f;
    reinterpret_cast<ShapePrototype*>(shape)->SetPose(*(const IntVec4*)&pose, *(const Vec4*)rotation);
    body = new RigidBodyPrototype();
    ((Eclipse::IGraphicsInternal*)body)->RegisterObject((unsigned int)shape);
    return body;
}

