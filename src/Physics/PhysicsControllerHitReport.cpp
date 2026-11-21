#include "../../include/Physics/PhysicsControllerHitReport.h"

class NxControllerShapeHitAction {
public:
    virtual void vf0();
    virtual int onShapeHit(void* hit);
};

namespace Physics {
int __cdecl ToNxControllerAction(int* action);
}

namespace Physics {
void* __cdecl FromNxControllerShapeHit(void* out, void* hit);
}

class NxControllerHitTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08(void* hit);
};

namespace Physics {
unsigned long long __cdecl FromNxControllersHit(void* hit);
}

// From src/Physics/0x00837C00_Physics_PhysicsControllerHitReport_onShapeHit.cpp
// FUNCTION: 0x00837C00
int Physics::PhysicsControllerHitReport::onShapeHit(void* hit)
{
    int action;
    __declspec(align(16)) int out[20];
    if (unk4 == 0) {
        return 0;
    }
    FromNxControllerShapeHit(out, hit);
    action = unk4->onShapeHit(out);
    return ToNxControllerAction(&action);
}

// From src/Physics/0x00837C60_Physics_PhysicsControllerHitReport_onControllerHit.cpp
// FUNCTION: 0x00837C60
int Physics::PhysicsControllerHitReport::onControllerHit(void* param_1)
{
    if (unk4 == 0) {
        return 0;
    }
    unsigned long long hit = FromNxControllersHit(param_1);
    int action = ((NxControllerHitTarget*)unk4)->vf08(&hit);
    return ToNxControllerAction(&action);
}

// From src/Physics/0x00837D30_Physics_PhysicsControllerHitReport_PhysicsControllerHitReport.cpp
// FUNCTION: 0x00837D30
Physics::PhysicsControllerHitReport::PhysicsControllerHitReport()
{
    unk4 = 0;
}
