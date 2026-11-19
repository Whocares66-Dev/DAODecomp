namespace Physics {
class PhysicsParticleActor {
public:
    void SetSphereRadius(float value);
};
}

namespace GraphicsStructures {

class SpriteParticle {
public:
    int pad0[0x20];  // 0x00..0x7F
};

class PhysicsSpriteParticle : public SpriteParticle {
public:
    void SetActorRadius(float radius);
    Physics::PhysicsParticleActor* actor;  // +0x80
    void* physicsScene;  // +0x84
};

}

// FUNCTION: 0x00553FB0
void GraphicsStructures::PhysicsSpriteParticle::SetActorRadius(float radius)
{
    if (actor != 0) {
        actor->SetSphereRadius(radius);
    }
}
