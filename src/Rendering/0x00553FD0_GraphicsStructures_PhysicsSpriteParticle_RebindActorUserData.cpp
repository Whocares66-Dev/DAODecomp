// Candidate for 0x00553FD0 GraphicsStructures::PhysicsSpriteParticle::RebindActorUserData.

namespace Stub {
class Stub {
public:
    void SetDword_0x14(void* owner);
};
}

namespace GraphicsStructures {

class SpriteParticle {
public:
    int pad0[0x20];  // 0x00..0x7F
};

class PhysicsSpriteParticle : public SpriteParticle {
public:
    void RebindActorUserData();
    void* actor;         // +0x80
    void* physicsScene;  // +0x84
};

}

// FUNCTION: 0x00553FD0
void GraphicsStructures::PhysicsSpriteParticle::RebindActorUserData()
{
    if (actor != 0) {
        ((Stub::Stub*)actor)->SetDword_0x14(this);
    }
}
