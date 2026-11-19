// Candidate for 0x00819980 Physics::PhysicsParticleActor::IsDynamic. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class PhysicsParticleActor {
public:
    int pad0[3];
    int unk0C;
    bool IsDynamic();
};
}

// FUNCTION: 0x00819980
bool Physics::PhysicsParticleActor::IsDynamic()
{
    return unk0C == 0;
}
