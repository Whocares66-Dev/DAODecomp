#pragma once
#include "Math/Vector3f.h"
#include "Physics/IPhysicsController.h"
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxController.h>
#pragma pop_macro("max")
#pragma pop_macro("min")

namespace Physics
{
// The shape result travels in the caller's 0x50-byte return slot at 0x00837C00.
// The two controller pointers are returned together in EDX:EAX at 0x008377D0.
struct ControllerShapeHit
{
    IPhysicsController *controller;
    Vector3f worldPos;
    Vector3f worldNormal;
    Vector3f dir;
    float length;
};

struct ControllersHit
{
    IPhysicsController *controller;
    IPhysicsController *other;
};

ControllerShapeHit __cdecl FromNxControllerShapeHit(const NxControllerShapeHit *hit);
ControllersHit __cdecl FromNxControllersHit(const NxControllersHit *hit);
NxControllerAction __cdecl ToNxControllerAction(int *action);

class PhysicsControllerHitReport : public NxUserControllerHitReport
{
  public:
    PhysicsControllerHitReport(); // 0x00837D30
    virtual NxControllerAction onShapeHit(const NxControllerShapeHit &hit);
    virtual NxControllerAction onControllerHit(const NxControllersHit &hit);
    void SetUserObject(IControllerHitHandler *obj); // folded with Stub::SetDword_0x4 (0x00837BF0)
    IControllerHitHandler *GetUserObject();         // folded with Stub::GetDword_0x4 (0x00A222A0)
    IControllerHitHandler *handler;                 // +0x4
};

// NxController::getUserData() points to the block allocated by PhysicsScene::CreateController.
struct ControllerHitReportBlock
{
    IPhysicsController *controller;    // +0x0, set by the capsule or box constructor
    PhysicsControllerHitReport report; // +0x4, the callback passed to PhysX

    ControllerHitReportBlock() : controller(0)
    {
    }
};
} // namespace Physics
