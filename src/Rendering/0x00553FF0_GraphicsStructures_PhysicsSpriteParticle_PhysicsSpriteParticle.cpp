// Candidate for 0x00553FF0 GraphicsStructures::PhysicsSpriteParticle::~PhysicsSpriteParticle.

namespace GraphicsStructures {

class SpriteParticle {
public:
    ~SpriteParticle();
    int pad0[0x20];  // 0x00..0x7F
};

class PhysicsSpriteParticle : public SpriteParticle {
public:
    ~PhysicsSpriteParticle();
    void ReleasePhysicsActor();
    void* actor;         // +0x80
    void* physicsScene;  // +0x84
};

}

// FUNCTION: 0x00553FF0
GraphicsStructures::PhysicsSpriteParticle::~PhysicsSpriteParticle()
{
    ReleasePhysicsActor();
}
