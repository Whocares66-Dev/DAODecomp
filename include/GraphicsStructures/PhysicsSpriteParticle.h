#pragma once
#include <xmmintrin.h>
#include <math.h>
#include <new>
namespace std {
template<class T> struct char_traits;
template<class T> class allocator;
template<class T, class Traits, class Allocator> class basic_string;
}


namespace Physics {
class RigidBodyPrototype;
class PhysicsScene { public: void QueueObjectRelease(void*); };
class PhysicsParticleActor {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(void*); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(void*, int);
    PhysicsParticleActor(PhysicsScene*); void Create(const __m128&, const __m128&, float, RigidBodyPrototype&, void*, int);
    void* GetDword_0x14(); void ClearEmitter(); void SetSphereRadius(float);
    char pad4[0x14];
};
}
namespace GraphicsStructures {
class ObjectNodeEmitterBlueprint { public: char pad0[0x20c]; unsigned char splats; };
class ObjectNodeEmitter { public:
    __forceinline const ObjectNodeEmitterBlueprint& GetBlueprint() const { return *emitterBlueprint; }
    const std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >& GetPhysicsMaterial() const;
    char pad0[0x310]; ObjectNodeEmitterBlueprint* emitterBlueprint; char pad314[0x358-0x314]; float gravity;
};
class SpriteParticle { public:
    SpriteParticle(); ~SpriteParticle();
    // The vectors are __m128: 16-aligned (movaps) and trivially copyable (RemoveParticleSwapLast 0x005521E0 copies a
    // particle, 0x90 bytes, with rep movsd), element access by index.
    __m128 pos; __m128 velocity; char pad20[0x20]; __m128 A; __m128 B; __m128 rot; char pad70[5]; unsigned char flag75; char pad76[0xA];
};
class PhysicsSpriteParticle : public SpriteParticle { public:
    PhysicsSpriteParticle(); ~PhysicsSpriteParticle(); void ReleasePhysicsActor(); void SetActorRadius(float); void RebindActorUserData(); void* CopyActorFrom(void*);
    void CreatePhysicsActor(Physics::PhysicsScene*, ObjectNodeEmitter*); void UpdateFromPhysics(void*, void*, float); void OnContact(void*, void*);
    Physics::PhysicsParticleActor* actor; Physics::PhysicsScene* physicsScene;
};
}
