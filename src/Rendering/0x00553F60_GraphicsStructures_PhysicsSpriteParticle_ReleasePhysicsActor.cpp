namespace Physics {
class PhysicsParticleActor {
public:
    void* GetDword_0x14();
    void ClearEmitter();
};

class PhysicsScene {
public:
    void QueueObjectRelease(void* object);
};
}

namespace GraphicsStructures {

class SpriteParticle {
public:
    int pad0[0x20];  // 0x00..0x7F
};

class PhysicsSpriteParticle : public SpriteParticle {
public:
    void ReleasePhysicsActor();
    Physics::PhysicsParticleActor* actor;  // +0x80
    Physics::PhysicsScene* physicsScene;   // +0x84
};

}

// FUNCTION: 0x00553F60
void GraphicsStructures::PhysicsSpriteParticle::ReleasePhysicsActor()
{
    if (physicsScene != 0 && actor != 0) {
        if (actor->GetDword_0x14() == this) {
            actor->ClearEmitter();
            physicsScene->QueueObjectRelease(actor);
            actor = 0;
        }
    }
}
