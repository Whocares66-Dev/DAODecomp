// ObjectNode supplies placement new; suppress the duplicate CRT definition.
#define _NEW_
#include "GraphicsStructures/ObjectNode.h"
// These independently verified headers carry differing peripheral declarations.
#define wstring ParticleWideString
#define IMemoryFootprint ParticleMemoryFootprint
#define Matrix4x4f ParticleMatrix4x4f
#define ObjectNodeEmitterBlueprint ParticleEmitterBlueprint
#define ObjectNodeEmitter ParticleEmitter
// Add the known nonvirtual particle operation without changing its storage.
#define flag75 flag75; void UpdateOrientation(void*, void*, float)
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#undef flag75
#undef ObjectNodeEmitter
#undef ObjectNodeEmitterBlueprint
#undef Matrix4x4f
#undef IMemoryFootprint
#undef wstring
#undef _NEW_
namespace GraphicsStructures {

class ObjectNodeEmitterSprite : public ObjectNode {
public:
    virtual ~ObjectNodeEmitterSprite();
private:

};

class IfaceAt180 {
public:
    virtual void Notify180();
};

template<class T> class Array {
public:
    T* operator[](unsigned int index);
private:
    int pad[8];
};

template<class T>
class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitterSprite, public IfaceAt180 {
public:
    virtual ~ObjectNodeEmitterSpriteLinked();
    void UpdateParticles(void* context, float dt);
    unsigned int NextRingIndex(unsigned int index);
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
    virtual void vf2A();
    virtual void vf2B();
    virtual void vf2C();
    virtual void vf2D();
    virtual void vfB8(unsigned int index);
private:
    int pad1[(0x330 - 0x184) / 4];
public:
    int unk330[(0x500 - 0x330) / 4];
    Array<T> particles;
    unsigned int unk520;
    unsigned int unk524;
};

}

// FUNCTION: 0x00584FC0
template<class T>
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::UpdateParticles(void* context, float dt)
{
    unsigned int idx = unk520;
    if (idx != unk524) {
        do {
            PhysicsSpriteParticle* p = particles[idx];
            float zero = 0.0f;
            if (reinterpret_cast<float*>(p->pad20)[0] >= zero) {
                reinterpret_cast<float*>(p->pad20)[0] = dt + reinterpret_cast<float*>(p->pad20)[0];
            }
            bool dead = reinterpret_cast<float*>(p->pad20)[0] < zero;
            if (!dead) {
                dead = 1.0f <= reinterpret_cast<float*>(p->pad20)[1] * reinterpret_cast<float*>(p->pad20)[0];
            }
            if (dead) {
                unsigned int index = unk520;
                vfB8(index);
                while (index != idx) {
                    index = ((ObjectNodeEmitterSpriteLinked<SpriteParticle>*)this)->NextRingIndex(index);
                    vfB8(index);
                }
            } else {
                p->UpdateFromPhysics(context, unk330, dt);
            }
            idx = ((ObjectNodeEmitterSpriteLinked<SpriteParticle>*)this)->NextRingIndex(idx);
        } while (idx != unk524);
    }
    unsigned int i = unk520;
    if (i != unk524) {
        do {
            particles[i]->UpdateOrientation(context, unk330, dt);
            i = ((ObjectNodeEmitterSpriteLinked<SpriteParticle>*)this)->NextRingIndex(i);
        } while (i != unk524);
    }
}

template class GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>;
