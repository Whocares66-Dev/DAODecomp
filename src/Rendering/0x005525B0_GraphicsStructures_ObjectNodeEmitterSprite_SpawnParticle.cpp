// Complete the two missing member declarations at the ends of existing fields.
// Neither member changes the layout supplied by the particle header.
#define gravity gravity; void Birth(void*, void*, void*, unsigned)
#define flag75 flag75; void InitOrientation(void*, void*, float, float, void*)
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#undef flag75
#undef gravity
// The scene header has local declarations for three types also used by the particle header.
#define Vec4 SceneVec4
#define wstring SceneWideString
#define PhysicsScene ScenePhysicsScene
#include "Graphics/ISceneInstance.h"
#undef PhysicsScene
#undef wstring
#undef Vec4

namespace GraphicsStructures {

template<class T>
class Array {
public:
    void SetSize(unsigned n);
    T* operator[](unsigned i);
};

// Particle count is dispatched through slot 39 of the emitter.
class EmitterCountInterface {
public:
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
    virtual void vf3C() = 0;
    virtual void vf40() = 0;
    virtual void vf44() = 0;
    virtual void vf48() = 0;
    virtual void vf4C() = 0;
    virtual void vf50() = 0;
    virtual void vf54() = 0;
    virtual void vf58() = 0;
    virtual void vf5C() = 0;
    virtual void vf60() = 0;
    virtual void vf64() = 0;
    virtual void vf68() = 0;
    virtual void vf6C() = 0;
    virtual void vf70() = 0;
    virtual void vf74() = 0;
    virtual void vf78() = 0;
    virtual void vf7C() = 0;
    virtual void vf80() = 0;
    virtual void vf84() = 0;
    virtual void vf88() = 0;
    virtual void vf8C() = 0;
    virtual void vf90() = 0;
    virtual void vf94() = 0;
    virtual void vf98() = 0;
    virtual unsigned GetCount() = 0;
};

template<class T>
class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    void SpawnParticle(void* position, void* direction, void* updateContext, unsigned flag);
private:
    float unk35c;
    float unk360;
    float unk364;
    float unk368;
    char pad5[0x490 - 0x36c];
    char unk490;
    char pad6[0x500 - 0x491];
    Array<T> particles;
};

}

namespace GraphicsStructures { extern unsigned ParticleRandomSeedSpawn; }
extern const double g_randomScale15;

// FUNCTION: 0x005525B0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::SpawnParticle(void* position, void* direction, void* updateContext, unsigned flag)
{
    using namespace GraphicsStructures;
    const float& unk344 = *reinterpret_cast<const float*>(pad314 + 0x344 - 0x314);
    const float& unk348 = *reinterpret_cast<const float*>(pad314 + 0x348 - 0x314);
    EmitterCountInterface* emitter = reinterpret_cast<EmitterCountInterface*>(this);
    if (emitter->GetCount() < 0x100) {
        particles.SetSize(emitter->GetCount() + 1);
        PhysicsSpriteParticle* p = particles[emitter->GetCount() - 1];
        ObjectNodeEmitterSprite<PhysicsSpriteParticle>* __restrict self = this;
        unsigned seed1 = ParticleRandomSeedSpawn * 0x343fd + 0x269ec3;
        double sc = 6.103701889514923e-05;
        float t = (float)(int)((seed1 >> 16) & 0x7fff) * sc - 1.0;
        float fStack = t * unk348 + unk344;
        if (fStack <= 0.0f) {
            fStack = unk344;
        }
        seed1 = seed1 * 0x343fd + 0x269ec3;
        *reinterpret_cast<float*>(p->pad20 + 4) = 1.0f / fStack;
        *reinterpret_cast<float*>(p->pad20 + 0) = 0.0f;
        PhysicsSpriteParticle* __restrict spinParticle = p;
        unsigned seed2 = (seed1 >> 16) & 0x7fff; seed1 = seed1 * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpawn = seed1;
        float t2 = (float)(int)seed2 * sc - 1.0;
        *reinterpret_cast<float*>(spinParticle->pad20 + 12) = t2 * self->unk360 + self->unk35c;
        float t3 = (float)(int)((seed1 >> 16) & 0x7fff) * sc - 1.0;
        *reinterpret_cast<float*>(p->pad20 + 8) = t3 * unk368 + 1.0f;
        
        if (*reinterpret_cast<const unsigned char*>(emitterBlueprint->pad0 + 0x203) != 0) {
            unsigned seed4 = seed1 * 0x343fd + 0x269ec3;
            ParticleRandomSeedSpawn = seed4;
            *reinterpret_cast<float*>(p->pad20 + 16) = (float)(int)((seed4 >> 16) & 0x7fff) * 3.0518509447574615e-05;
        } else { *reinterpret_cast<float*>(p->pad20 + 16) = 0.0f; }
        Birth(p, position, direction, flag);
        if (*reinterpret_cast<const unsigned char*>(emitterBlueprint->pad0 + 0x130) & 1) {
            p->CreatePhysicsActor(static_cast<Physics::PhysicsScene*>(reinterpret_cast<Graphics::ISceneInstance*>((*reinterpret_cast<Object**>(pad0 + 0x154))->vfA4())->GetPhysicsScene(0)), this);
        }
        p->InitOrientation(updateContext, (char*)this + 0x330, *reinterpret_cast<const float*>(emitterBlueprint->pad0 + 0x19c), *reinterpret_cast<const float*>(emitterBlueprint->pad0 + 0x1a0), &unk490);
    }
}



