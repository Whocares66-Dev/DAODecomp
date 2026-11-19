// Candidate for 0x008197B0 Physics::PhysicsParticleActor::GetNxActor.

namespace Physics {
class PhysicsParticleActor {
public:
    int pad0[2];
    void* unk8;
    void* GetNxActor(unsigned int index);
};
}

// FUNCTION: 0x008197B0
void* Physics::PhysicsParticleActor::GetNxActor(unsigned int index)
{
    if (index > 0) {
        return 0;
    }
    return unk8;
}
