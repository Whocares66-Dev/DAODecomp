namespace Math {
class __declspec(align(16)) Matrix4x4f {
public:
    float m[16];
    void GetTranslationDivW(float* out);
};
}

namespace Physics {
class PhysicsParticleActor {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* out);
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8(void* ptr, int mode);
};
}

namespace GraphicsStructures {

class SpriteParticle {
public:
    int pad0[0x20];  // 0x00..0x7F
};

class PhysicsSpriteParticle : public SpriteParticle {
public:
    void UpdateFromPhysics(void* updateContext, void* emitterParams, float dt);
    Physics::PhysicsParticleActor* actor;  // +0x80
    void* physicsScene;  // +0x84
};

}

// FUNCTION: 0x00554220
void GraphicsStructures::PhysicsSpriteParticle::UpdateFromPhysics(void* updateContext, void* emitterParams, float dt)
{
    Math::Matrix4x4f mtx;
    if (actor != 0) {
        actor->Slot8((char*)emitterParams + 0xa0, 5);
        actor->Slot2(&mtx);
        mtx.GetTranslationDivW((float*)this);
    }
}
