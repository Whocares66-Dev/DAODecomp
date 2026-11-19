// Candidate for 0x008197E0 Physics::PhysicsParticleActor::SetRoomId. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
void __cdecl SetActorRoomId(void* actor, int roomId);

class PhysicsParticleActor {
public:
    int pad0[2];
    void* unk8;
    void SetRoomId(int roomId);
};
}

// FUNCTION: 0x008197E0
void Physics::PhysicsParticleActor::SetRoomId(int roomId)
{
    SetActorRoomId(unk8, roomId);
}
