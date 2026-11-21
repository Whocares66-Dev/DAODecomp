#include "Physics/ShapePrototype.h"

namespace Physics {
class PhysicsScene;

class SphereShapePrototype : public ShapePrototype {
public:
    SphereShapePrototype(float radius);
    float radius;
    int unkE4[3];
};

class __declspec(align(16)) RigidBodyPrototype : public Graphics::IMemoryFootprint {
public:
    RigidBodyPrototype();
    virtual ~RigidBodyPrototype();
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
    void AddShape(ShapePrototype*);
    char pad4[0x50 - 4];
    int unk50;
    char pad54[0x80 - 0x54];
};

class PhysicsParticleActor {
public:
    PhysicsParticleActor(PhysicsScene* scene);
    void Create(const Vec4& position, const Vec4& velocity, float gravity,
                RigidBodyPrototype& body, void* owner, int type);
    char pad0[0x18];
};
}

namespace GraphicsStructures {
class ObjectNodeEmitterBlueprint {
public:
    char pad0[0x20c];
    unsigned char splats;
};

class ObjectNodeEmitter {
public:
    __forceinline const ObjectNodeEmitterBlueprint& GetBlueprint() const
    {
        return *emitterBlueprint;
    }
    const std::wstring& GetPhysicsMaterial() const;
    char pad0[0x310];
    ObjectNodeEmitterBlueprint* emitterBlueprint;
    char pad314[0x358 - 0x314];
    float gravity;
};

class SpriteParticle {
public:
    Vec4 pos;
    Vec4 velocity;
    char pad20[0x75 - 0x20];
    unsigned char flag75;
    char pad76[0x80 - 0x76];
};

class PhysicsSpriteParticle : public SpriteParticle {
public:
    void CreatePhysicsActor(Physics::PhysicsScene* scene, ObjectNodeEmitter* emitter);
    Physics::PhysicsParticleActor* actor;
    Physics::PhysicsScene* physicsScene;
};
}

// FUNCTION: 0x00554080
void GraphicsStructures::PhysicsSpriteParticle::CreatePhysicsActor(Physics::PhysicsScene* scene, ObjectNodeEmitter* emitter)
{
    physicsScene = scene;
    flag75 = 0;
    int actorType = 1;
    int shapeType = 1;
    Physics::RigidBodyPrototype body;
    Physics::SphereShapePrototype* sphere = new Physics::SphereShapePrototype(0.1f);
    sphere->unkD0 = 0x40;
    if (emitter->GetBlueprint().splats == 1) {
        actorType = 6;
        shapeType = 6;
    }
    sphere->unkD4 = shapeType;
    sphere->name74 = emitter->GetPhysicsMaterial();
    sphere->b71 = true;
    body.AddShape(sphere);
    body.unk50 = 0;
    Physics::PhysicsParticleActor* particleActor = new Physics::PhysicsParticleActor(physicsScene);
    float gravity = emitter->gravity;
    particleActor->Create(pos, velocity, gravity, body, this, static_cast<const volatile int&>(actorType));
    actor = particleActor;
}
