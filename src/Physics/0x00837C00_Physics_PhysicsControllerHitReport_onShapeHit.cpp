// Candidate for 0x00837C00 Physics::PhysicsControllerHitReport::onShapeHit. Check: python tools/daocheck.py <this file>

class NxControllerShapeHitAction {
public:
    virtual void vf0();
    virtual int onShapeHit(void* hit);
};

namespace Physics {
class PhysicsControllerHitReport {
public:
    int onShapeHit(void* hit);
    int unk0;
    NxControllerShapeHitAction* unk4;
};

int __cdecl ToNxControllerAction(int* action);
void* __cdecl FromNxControllerShapeHit(void* out, void* hit);
}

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
