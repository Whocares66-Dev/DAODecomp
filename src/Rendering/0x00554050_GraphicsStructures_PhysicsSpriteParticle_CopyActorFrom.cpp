namespace GraphicsStructures {

class SpriteParticle {
public:
    SpriteParticle();
    int pad0[0x20];  // 0x00..0x7F
};

class PhysicsSpriteParticle : public SpriteParticle {
public:
    PhysicsSpriteParticle();
    void* CopyActorFrom(void* other);
    void RebindActorUserData();
    void* actor;         // +0x80
    void* physicsScene;  // +0x84
};

}

// FUNCTION: 0x00554050
void* GraphicsStructures::PhysicsSpriteParticle::CopyActorFrom(void* other)
{
    actor = ((PhysicsSpriteParticle*)other)->actor;
    physicsScene = ((PhysicsSpriteParticle*)other)->physicsScene;
    RebindActorUserData();
    return this;
}
