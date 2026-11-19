// Candidate for 0x0081F0E0 Physics::PhysicsActor::IsStatic. Check: python tools/daocheck.py <this file>

namespace Physics {
class PhysicsActor {
public:
    bool IsStatic() const;
private:
    int pad0[0x10];
public:
    int unk40;
};
}

// FUNCTION: 0x0081F0E0
bool Physics::PhysicsActor::IsStatic() const {
    return unk40 == 2;
}
