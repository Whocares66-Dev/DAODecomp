#pragma once
#include "Math/Vector3f.h"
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
// The two controller ids are returned together in EDX:EAX at 0x008377D0.
struct ControllerShapeHit
{
    unsigned int id;
    Vector3f worldPos;
    Vector3f worldNormal;
    Vector3f dir;
    float length;
};

struct ControllersHit
{
    unsigned int id, otherId;
};

ControllerShapeHit __cdecl FromNxControllerShapeHit(const NxControllerShapeHit *hit);
ControllersHit __cdecl FromNxControllersHit(const NxControllersHit *hit);
NxControllerAction __cdecl ToNxControllerAction(int *action);

// The handler the hit report forwards to (one object; the report calls its slots 1 and 2).
class IControllerHitHandler
{
  public:
    virtual void vf00();
    virtual int onShapeHit(ControllerShapeHit *hit);
    virtual int onControllerHit(ControllersHit *hit);
};

class PhysicsControllerHitReport : public NxUserControllerHitReport
{
  public:
    PhysicsControllerHitReport(); // 0x00837D30
    virtual NxControllerAction onShapeHit(const NxControllerShapeHit &hit);
    virtual NxControllerAction onControllerHit(const NxControllersHit &hit);
    IControllerHitHandler *handler;
};
} // namespace Physics
