#pragma once
#include <xmmintrin.h>
#include <math.h>
#include <new>
namespace std { class wstring { public: wstring(); ~wstring(); wstring& operator=(const wstring&); int pad0[7]; }; }
namespace Graphics { class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint(unsigned int*, unsigned int*) = 0; }; }
struct Vec4f { float x,y,z,w; Vec4f() { x=0; y=0; z=0; w=1; } Vec4f(const Vec4f& o) { x=o.x; y=o.y; z=o.z; w=o.w; } };
struct IntVec4 { int x,y,z,w; };
struct __declspec(align(16)) Vec4 { float x,y,z,w; };
namespace Math { class __declspec(align(16)) Matrix4x4f { public: float m[16]; void GetTranslationDivW(float* out); }; }
namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    ShapePrototype();
    ShapePrototype(int kind, const Vec4f& a, const Vec4f& b);
    virtual ShapePrototype* Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
    void SetPose(const IntVec4&, const Vec4&);
    void GetLocalPose(Math::Matrix4x4f* __restrict);
    void CopyCommonFieldsTo(void*);
    int unk4; std::wstring name8; int pad1[3]; Vec4f v30, v40, v50, v60;
    union { bool b70; volatile unsigned char flag; }; bool b71; std::wstring name74;
    Math::Matrix4x4f m90; int unkD0, unkD4; float unkD8; bool unkDC;
};
class SphereShapePrototype : public ShapePrototype { public: SphereShapePrototype(float); float radius; int unkE4[3]; };
class __declspec(align(16)) RigidBodyPrototype : public Graphics::IMemoryFootprint {
public: RigidBodyPrototype(); virtual ~RigidBodyPrototype(); virtual void GetMemoryFootprint(unsigned int*, unsigned int*); void AddShape(ShapePrototype*); char pad4[0x50-4]; int unk50; char pad54[0x80-0x54];
};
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
    const std::wstring& GetPhysicsMaterial() const;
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
