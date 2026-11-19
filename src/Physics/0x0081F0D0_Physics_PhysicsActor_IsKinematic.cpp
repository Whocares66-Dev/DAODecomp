// Candidate for 0x0081F0D0 Physics::PhysicsActor::IsKinematic. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class PhysicsActor {
public:
    bool IsKinematic() const;
private:
    int pad0[0x10];
public:
    int unk40;
};
}

// FUNCTION: 0x0081F0D0
bool Physics::PhysicsActor::IsKinematic() const {
    return unk40 == 1;
}
