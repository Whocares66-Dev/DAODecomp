#include "GraphicsStructures/PhysicsSpriteParticle.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

#pragma warning(disable: 4483)
// These three member functions are omitted from the shared header.
extern "C" void __cdecl __identifier("?UpdateSplats@ObjectNodeEmitter@GraphicsStructures@@QAEXM@Z")();
extern "C" void __cdecl __identifier("?SpawnSplat@ObjectNodeEmitter@GraphicsStructures@@QAEXPAVSpriteParticle@2@@Z")();
extern "C" void __cdecl __identifier("?UpdateOrientation@SpriteParticle@GraphicsStructures@@QAEXPAX0M@Z")();
typedef void (__thiscall *UpdateSplatsMethod)(ObjectNodeEmitter*, float);
typedef void (__thiscall *SpawnSplatMethod)(ObjectNodeEmitter*, SpriteParticle*);
typedef void (__thiscall *UpdateOrientationMethod)(SpriteParticle*, void*, void*, float);

template<class T> class Array {
public:
    T* operator[](unsigned int index);
private:
    int pad[3];
};

template<class T>
class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    __forceinline unsigned int GetParticleCount() {
        typedef unsigned int (__thiscall *CountMethod)(ObjectNodeEmitter*);
        return (*reinterpret_cast<CountMethod**>(pad0))[0x27](this);
    }
    void UpdateParticles(void* updateContext, float dt);
    void RemoveParticleSwapLast(unsigned int index, Array<T>* array);
private:
    char pad35c[0x500 - sizeof(ObjectNodeEmitter)];
    Array<T> particles;
};

}

// FUNCTION: 0x005523E0
template<class T>
void GraphicsStructures::ObjectNodeEmitterSprite<T>::UpdateParticles(void* updateContext, float dt)
{
    reinterpret_cast<UpdateSplatsMethod>(&__identifier("?UpdateSplats@ObjectNodeEmitter@GraphicsStructures@@QAEXM@Z"))(this, dt);
    float rate = 0.0f;
    ObjectNodeEmitterBlueprint* ep = emitterBlueprint;
    if (ep->pad0[0x200] != 0) {
        unsigned int frameCount = static_cast<unsigned char>(ep->pad0[0x202]) * static_cast<unsigned char>(ep->pad0[0x201]);
        rate = (*reinterpret_cast<const float*>(&ep->pad0[0x204]) * dt) / (float)frameCount;
    }
    unsigned int count = GetParticleCount();
    unsigned int index = 0;
    if (count > 0) {
        do {
            T* p = particles[index];
            float& age = *reinterpret_cast<float*>(&p->pad20[0]);
            float zero = 0.0f;
            if (age >= zero) {
                age += dt;
            }
            bool updateOrientation = false;
            if (p->flag75 == 1) {
                reinterpret_cast<SpawnSplatMethod>(&__identifier("?SpawnSplat@ObjectNodeEmitter@GraphicsStructures@@QAEXPAVSpriteParticle@2@@Z"))(this, p);
            removeParticle:
                RemoveParticleSwapLast(index, &particles);
                --index;
                --count;
            } else {
                if (age < zero || 1.0 <= *reinterpret_cast<float*>(&p->pad20[4]) * age)
                    goto removeParticle;
                p->UpdateFromPhysics(updateContext, &pad314[0x330 - 0x314], dt);
                updateOrientation = true;
            }
            if (updateOrientation) {
                reinterpret_cast<UpdateOrientationMethod>(&__identifier("?UpdateOrientation@SpriteParticle@GraphicsStructures@@QAEXPAX0M@Z"))(p, updateContext, &pad314[0x330 - 0x314], dt);
                *reinterpret_cast<float*>(&p->pad20[0x10]) += static_cast<const volatile float&>(rate);
            }
            ++index;
        } while (index < count);
    }
}

template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::UpdateParticles(void*, float);
