#pragma once
#include <xmmintrin.h>
#include <math.h>
#include <new>
namespace std {
template<class T> struct char_traits;
template<class T> class allocator;
template<class T, class Traits, class Allocator> class basic_string;
}


struct Vec4f { float x,y,z,w; Vec4f() { x=0; y=0; z=0; w=1; } Vec4f(const Vec4f& o) { x=o.x; y=o.y; z=o.z; w=o.w; } };
struct IntVec4 { int x,y,z,w; };
struct __declspec(align(16)) Vec4 { float x,y,z,w; };
namespace Math { class __declspec(align(16)) Matrix4x4f { public: float m[16]; void GetTranslationDivW(float* out); }; }
namespace Physics {
class RigidBodyPrototype;
class PhysicsScene { public: void QueueObjectRelease(void*); };
class PhysicsParticleActor {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(void*); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(void*, int);
    PhysicsParticleActor(PhysicsScene*); void Create(const Vec4&, const Vec4&, float, RigidBodyPrototype&, void*, int);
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
    Vec4 pos; Vec4 velocity; char pad20[0x20]; Vec4 A; Vec4 B; Vec4 rot; char pad70[5]; unsigned char flag75; char pad76[0xA];
};
class PhysicsSpriteParticle : public SpriteParticle { public:
    PhysicsSpriteParticle(); ~PhysicsSpriteParticle(); void ReleasePhysicsActor(); void SetActorRadius(float); void RebindActorUserData(); void* CopyActorFrom(void*);
    void CreatePhysicsActor(Physics::PhysicsScene*, ObjectNodeEmitter*); void UpdateFromPhysics(void*, void*, float); void OnContact(void*, void*);
    Physics::PhysicsParticleActor* actor; Physics::PhysicsScene* physicsScene;
};
}
