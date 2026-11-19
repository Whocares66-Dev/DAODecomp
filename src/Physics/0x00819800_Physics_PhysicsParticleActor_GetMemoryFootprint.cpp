// Candidate for 0x00819800 Physics::PhysicsParticleActor::GetMemoryFootprint.

namespace Physics {
class PhysicsParticleActor {
public:
    int pad0[5];
    int unk14;
    void GetMemoryFootprint(unsigned int* sizeOut, unsigned int* extraOut);
};
}

// FUNCTION: 0x00819800
void Physics::PhysicsParticleActor::GetMemoryFootprint(unsigned int* sizeOut, unsigned int* extraOut)
{
    *sizeOut = 0;
    *extraOut = 0;
    *sizeOut = *sizeOut + 0x18;
}
