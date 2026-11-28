#include "Physics/PhysicsControllerHitReport.h"

class NxControllerShapeHitAction
{
  public:
    virtual void vf0();
    virtual int onShapeHit(void *hit);
};

namespace Physics
{
int __cdecl ToNxControllerAction(int *action);
}

namespace Physics
{
void *__cdecl FromNxControllerShapeHit(void *out, void *hit);
}

class NxControllerHitTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08(void *hit);
};

namespace Physics
{
unsigned long long __cdecl FromNxControllersHit(void *hit);
}

// From src/Physics/0x00837C00_Physics_PhysicsControllerHitReport_onShapeHit.cpp
// FUNCTION: 0x00837C00
NxControllerAction Physics::PhysicsControllerHitReport::onShapeHit(const NxControllerShapeHit &hit)
{
    int action;
    __declspec(align(16)) int out[20];
    if (unk4 == 0)
    {
        return NX_ACTION_NONE;
    }
    FromNxControllerShapeHit(out, (void *)&hit);
    action = unk4->onShapeHit(out);
    return (NxControllerAction)ToNxControllerAction(&action);
}

// From
// src/Physics/0x00837C60_Physics_PhysicsControllerHitReport_onControllerHit.cpp
// FUNCTION: 0x00837C60
NxControllerAction Physics::PhysicsControllerHitReport::onControllerHit(const NxControllersHit &param_1)
{
    if (unk4 == 0)
    {
        return NX_ACTION_NONE;
    }
    unsigned long long hit = FromNxControllersHit((void *)&param_1);
    int action = ((NxControllerHitTarget *)unk4)->vf08(&hit);
    return (NxControllerAction)ToNxControllerAction(&action);
}

// From
// src/Physics/0x00837D30_Physics_PhysicsControllerHitReport_PhysicsControllerHitReport.cpp
// FUNCTION: 0x00837D30
Physics::PhysicsControllerHitReport::PhysicsControllerHitReport()
{
    unk4 = 0;
}
