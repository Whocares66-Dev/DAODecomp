// Candidate for 0x00837C60 Physics::PhysicsControllerHitReport::onControllerHit. Check: python tools/daocheck.py <this file>

class NxUserControllerHitReport {
public:
    virtual void onShapeHit() = 0;
    virtual void onControllerHit() = 0;
    virtual void vf08();
};

// object pointed to by unk4: its slot 2 (offset 8) takes the hit and returns an action
class NxControllerHitTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08(void* hit);
};

namespace Physics {
class PhysicsControllerHitReport : public NxUserControllerHitReport {
public:
    PhysicsControllerHitReport();
    virtual void onShapeHit();
    virtual int onControllerHit(void* param_1);
    int unk4;
};

int __cdecl ToNxControllerAction(int* action);
unsigned long long __cdecl FromNxControllersHit(void* hit);
}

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
