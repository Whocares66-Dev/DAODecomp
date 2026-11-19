// Candidate for 0x008197D0 Physics::PhysicsParticleActor::ClearEmitter. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class PhysicsParticleActor {
public:
    int pad0[5];
    int unk14;
    void ClearEmitter();
};
}

// FUNCTION: 0x008197D0
void Physics::PhysicsParticleActor::ClearEmitter()
{
    unk14 = 0;
}
