#include <intrin.h>
namespace GraphicsStructures {

class SpriteParticle {
public:
    void RebindActorUserData();
    void Update(void* emitter, void* params, float dt);
    void UpdateOrientation(void* a, void* params, float dt);
private:
    char pad0[0x20];
public:
    float age;
    float inverseLife;
    int pad1[(0x30 - 0x28) / 4];
    float flipbookPosition;
    char pad2[0x75 - 0x34];
    unsigned char touchedWorld;
    char pad3[0x80 - 0x76];
};

template<class T> class Array {
public:
    T* operator[](unsigned int index);
    void SetSize(unsigned int n);
    int unk0;
    volatile int size;
    int pad[6];
};

class ObjectNodeEmitterBlueprint {
public:
    char pad0[0x200];
    unsigned char enabled;
    unsigned char unk201;
    unsigned char unk202;
    char pad1;
    float unk204;
};

class ObjectNodeEmitter {
public:
    virtual ~ObjectNodeEmitter();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual unsigned GetParticleCount();
    void UpdateSplats(float dt);
    void SpawnSplat(SpriteParticle* p);
private:
    int pad0[(0x180 - 0x4) / 4];
};


template<class T>
class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    void UpdateParticles(void* updateContext, float dt);
private:
    int pad1[(0x310 - 0x180) / 4];
    ObjectNodeEmitterBlueprint* emitterBlueprint;
    int pad2[(0x330 - 0x314) / 4];
    int unk330[(0x500 - 0x330) / 4];
    Array<T> particles;
};

}

// FUNCTION: 0x005528E0
template<class T>
void GraphicsStructures::ObjectNodeEmitterSprite<T>::UpdateParticles(void* updateContext, float dt)
{
    UpdateSplats(dt);
    float rate = 0.0f;
    ObjectNodeEmitterBlueprint* prm = emitterBlueprint;
    if (prm->enabled) {
        rate = (prm->unk204 * dt) / (float)(unsigned)(prm->unk202 * prm->unk201);
    }
    unsigned int count = GetParticleCount();
    unsigned int index = 0;
    if (index < count) {
        Array<T>* arr = &particles;
        do {
            T* p = (*arr)[index];
            if (p->age >= 0.0f) {
                p->age = p->age + dt;
            }

            bool dead = true;
            if (p->touchedWorld == 1) {
                SpawnSplat(p);
                int num = arr->size;
                unsigned last = num - 1;
                if (index != last) {
                    *(*arr)[index] = *(*arr)[last];
                }
                (*arr)[index]->RebindActorUserData();
                arr->SetSize(last);
                --index;
                --count;
            } else {
                if (!(p->age < 0.0f))
                    dead = 1.0 <= p->inverseLife * p->age;
                if (dead) {
                    int num = arr->size;
                    unsigned last = num - 1;
                    if (index != last) {
                        T* from = (*arr)[last];
                        T* to = (*arr)[index];
                        *to = *from;
                        last = static_cast<const volatile unsigned&>(last);
                        _ReadWriteBarrier();
                    }
                    (*arr)[index]->RebindActorUserData();
                    arr->SetSize(last);
                    --index;
                    --count;
                } else {
                    p->Update(updateContext, unk330, dt);
                }
            }
            if (!dead) {
                p->UpdateOrientation(updateContext, unk330, dt);
                p->flipbookPosition += static_cast<const volatile float&>(rate);
            }
            index = index + 1;
        } while (index < count);
    }
}

template class GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>;

