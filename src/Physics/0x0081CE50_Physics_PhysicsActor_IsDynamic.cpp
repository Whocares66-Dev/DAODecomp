// Candidate for 0x0081CE50 Physics::PhysicsActor::IsDynamic. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class PhysicsActor {
public:
    bool IsDynamic() const;
private:
    int pad0[0x10];
public:
    int unk40;
};
}

// FUNCTION: 0x0081CE50
bool Physics::PhysicsActor::IsDynamic() const {
    return unk40 == 0;
}
