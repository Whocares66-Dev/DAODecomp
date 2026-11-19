// Candidate for 0x008199A0 Physics::PhysicsParticleActor::IsStatic. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class PhysicsParticleActor {
public:
    int pad0[3];
    int unk0C;
    bool IsStatic();
};
}

// FUNCTION: 0x008199A0
bool Physics::PhysicsParticleActor::IsStatic()
{
    return unk0C == 2;
}
