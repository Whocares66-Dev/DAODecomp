// Keep independent support declarations from the verified headers distinct.
#define Vector4f MatrixVector4f
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
#undef Vector4f
#define Object SceneObject
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
#undef Object
#define wstring ParticleWstring
#define Vec4 ParticleVec4
#define Matrix4x4f ParticleMatrix4x4f
#define PhysicsScene ParticlePhysicsScene
#define ObjectNodeEmitter ParticleObjectNodeEmitter
#define ObjectNodeEmitterBlueprint ParticleObjectNodeEmitterBlueprint
#include "GraphicsStructures/PhysicsSpriteParticle.h"  // verified class header (tools/adopt.py)
#undef ObjectNodeEmitterBlueprint
#undef ObjectNodeEmitter
#undef PhysicsScene
#undef Matrix4x4f
#undef Vec4
#undef wstring

namespace GraphicsStructures {

extern unsigned int ParticleRandomSeedRibbon;

template<class T>
class Array {
public:
    T* operator[](unsigned int index);
private:
    int pad[8];
};

// virtual object held at +0x154 (slots 0x29 and 0x38 are used)
class Object {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual Graphics::ISceneInstance* vf29();
    virtual void vf2A();
    virtual void vf2B();
    virtual void vf2C();
    virtual void vf2D();
    virtual void vf2E();
    virtual void vf2F();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual float GetScale();
};

class ObjectNodeEmitterBlueprint {
public:
    char pad0[0x130];
    unsigned char flags130;
    char pad1[0x2b0 - 0x131];
    unsigned int unk2b0;
};

class ObjectNodeEmitter {
public:
    void Birth(SpriteParticle* particle, float* position, float* direction, bool useGivenDirection);
};

template<class T> class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitter {
public:
    void SpawnParticle(float* position, float* direction, void* unused, unsigned char useGivenDirection);
    unsigned int NextRingIndex(unsigned int index);
private:
    char pad0[0x60];
    Math::Matrix4x4f unk60;
    char pad1[0x154 - 0x60 - sizeof(Math::Matrix4x4f)];
    Object* unk154;
    char pad2[0x310 - 0x158];
    ObjectNodeEmitterBlueprint* unk310;
    char pad3[0x344 - 0x314];
    float unk344;
    char pad4[0x35c - 0x348];
    float unk35c;
    float unk360;
    float unk364;
    float unk368;
    char pad5[0x500 - 0x36c];
    Array<SpriteParticle> particles;
    unsigned int unk520;
    unsigned int unk524;
    unsigned int unk528;
};

}

// FUNCTION: 0x00584A90
template<class T> void GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::SpawnParticle(float* position, float* direction, void* unused, unsigned char useGivenDirection)
{
    unsigned int cur = unk524;
    unsigned int ring = NextRingIndex(cur);
    unsigned int cnt = unk310->unk2b0;
    if (cnt > 0) {
        unk528 = (unk528 + 1) % cnt;
    }
    if (ring != unk520) {
        SpriteParticle* p = particles[cur];
        unsigned int seed = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
        int a = (seed >> 16) & 0x7fff;
        ((float*)p->pad20)[1] = 1.0f / unk344;
        ((float*)p->pad20)[0] = 0.0f;
        seed = seed * 0x343fd + 0x269ec3;
        ParticleRandomSeedRibbon = seed;
        ((float*)p->pad20)[3] = (float)(a * 6.103701889514923e-05 - 1.0) * unk360 + unk35c;
        ((float*)p->pad20)[2] = (float)((float)(int)((seed >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0) * unk368 + 1.0f;
        Birth(p, position, direction, false);
        float local_10[4];
        local_10[0] = 0.0f;
        local_10[1] = 0.0f;
        local_10[2] = 0.0f;
        local_10[3] = 1.0f;
        unk60.ToQuaternion(local_10, unk154->GetScale());
        if (unk310->flags130 & 1) {
            ParticleObjectNodeEmitter* emitter = reinterpret_cast<ParticleObjectNodeEmitter*>(this);
            ((PhysicsSpriteParticle*)p)->CreatePhysicsActor(reinterpret_cast<Physics::ParticlePhysicsScene*>(unk154->vf29()->GetPhysicsScene(0)), emitter);
        }
        unk524 = ring;
    }
}

template class GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>;
