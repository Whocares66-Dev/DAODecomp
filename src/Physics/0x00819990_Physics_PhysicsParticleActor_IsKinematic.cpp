// Candidate for 0x00819990 Physics::PhysicsParticleActor::IsKinematic. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class PhysicsParticleActor {
public:
    int pad0[3];
    int unk0C;
    bool IsKinematic();
};
}

// FUNCTION: 0x00819990
bool Physics::PhysicsParticleActor::IsKinematic()
{
    return unk0C == 1;
}
