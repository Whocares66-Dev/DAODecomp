// The independently consolidated headers have overlapping auxiliary declarations.
#define Vector4f MatrixVector4f
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
#undef Vector4f
#define Vec4 SceneVec4
#define PhysicsScene ScenePhysicsScene
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
#undef PhysicsScene
#undef Vec4
#define wstring ParticleWstring
#define Matrix4x4f ParticleMatrix4x4f
// Supply the emitter operation omitted by the particle header, without changing its layout.
#define gravity gravity; void Birth(PhysicsSpriteParticle*, float*, float*, unsigned char)
namespace GraphicsStructures { class PhysicsSpriteParticle; }
#include "GraphicsStructures/PhysicsSpriteParticle.h"  // verified class header (tools/adopt.py)
#undef gravity
#undef Matrix4x4f
#undef wstring

namespace GraphicsStructures {

class SpriteParticle;
class PhysicsSpriteParticle;

class PhysicsFlags {
public:
    char pad0[0x130];
    unsigned char unk130;
    char pad1[0x2b0 - 0x131];
    unsigned int unk2b0;
};

class EmitterSceneOwner {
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
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual Graphics::ISceneInstance* vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual float vf56();
};

template<class T>
class Array {
public:
    void* operator[](unsigned int index);
private:
    char pad0[0x20];
};

struct Quat4 {
    float x, y, z, w;
};

template<class T>
class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitter {
public:
    void SpawnParticle(float* position, float* direction, void* unused, unsigned char useGivenDirection);
    unsigned int NextRingIndex(unsigned int index);
private:
    __forceinline Math::Matrix4x4f& Matrix60() { return *(Math::Matrix4x4f*)(pad0 + 0x60); }
    __forceinline EmitterSceneOwner* Owner154() { return *(EmitterSceneOwner**)(pad0 + 0x154); }
    __forceinline PhysicsFlags* Flags310() { return (PhysicsFlags*)emitterBlueprint; }
    __forceinline float& Rate344() { return *(float*)(pad314 + 0x344 - 0x314); }
    float unk35c;
    float unk360;
    char pad4[0x368 - 0x364];
    float unk368;
    char pad5[0x500 - 0x36c];
    Array<PhysicsSpriteParticle> particles;
    unsigned int unk520;
    unsigned int unk524;
    unsigned int unk528;
};

}


namespace GraphicsStructures {
extern unsigned int ParticleRandomSeedRibbon;
}

// FUNCTION: 0x00584E10
template<class T>
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::SpawnParticle(float* position, float* direction, void* unused, unsigned char useGivenDirection)
{
    unsigned int idx = unk524;
    unsigned int next = ((ObjectNodeEmitterSpriteLinked<SpriteParticle>*)this)->NextRingIndex(idx);
    unsigned int count = Flags310()->unk2b0;
    if (count > 0) {
        unk528 = (unk528 + 1) % count;
    }
    if (next != unk520) {
        PhysicsSpriteParticle* __restrict p = (PhysicsSpriteParticle*)particles[idx];
        ObjectNodeEmitterSpriteLinked<T>* __restrict self = this;
        unsigned int s1 = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
        int r1 = (int)((s1 >> 16) & 0x7fff);
        ((float*)p->pad20)[1] = 1.0f / Rate344();
        ((float*)p->pad20)[0] = 0.0f;
        ((float*)p->pad20)[3] = (float)((float)r1 * 6.103701889514923e-05 - 1.0) * self->unk360 + self->unk35c;
        ParticleRandomSeedRibbon = s1 * 0x343fd + 0x269ec3;
        ((float*)p->pad20)[2] = (float)((float)(int)((ParticleRandomSeedRibbon >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0) * self->unk368 + 1.0;
        Birth(p, position, direction, false);
        Quat4 q;
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 0.0f;
        q.w = 1.0f;
        Matrix60().ToQuaternion(&q.x, (float)Owner154()->vf56());
        if ((Flags310()->unk130 & 1) != 0) {
            p->CreatePhysicsActor((Physics::PhysicsScene*)Owner154()->vf41()->GetPhysicsScene(0), this);
        }
        unk524 = next;
    }
}

template class GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>;
