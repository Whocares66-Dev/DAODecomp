#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

class SpriteParticle;

class ObjectNodeEmitterSprite : public ObjectNode {
public:
    virtual ~ObjectNodeEmitterSprite();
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

class SpriteParticle {
public:
    void Update(void* emitter, void* params, float dt);
    void UpdateOrientation(void* a, void* params, float dt);
private:
    char pad0[0x20];
public:
    float age;
    float inverseLife;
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
    Array<SpriteParticle> particles;
    unsigned int unk520;
    unsigned int unk524;
};

}

// FUNCTION: 0x00584C20
template<class T>
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::UpdateParticles(void* context, float dt)
{
    unsigned int idx = unk520;
    if (idx != unk524) {
        do {
            SpriteParticle* p = particles[idx];
            float zero = 0.0f;
            if (p->age >= zero) {
                p->age = dt + p->age;
            }
            bool dead = p->age < zero;
            if (!dead) {
                dead = 1.0f <= p->inverseLife * p->age;
            }
            if (dead) {
                unsigned int index = unk520;
                vfB8(index);
                while (index != idx) {
                    index = NextRingIndex(index);
                    vfB8(index);
                }
            } else {
                p->Update(context, unk330, dt);
            }
            idx = NextRingIndex(idx);
        } while (idx != unk524);
    }
    unsigned int i = unk520;
    if (i != unk524) {
        do {
            particles[i]->UpdateOrientation(context, unk330, dt);
            i = NextRingIndex(i);
        } while (i != unk524);
    }
}

template class GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>;
