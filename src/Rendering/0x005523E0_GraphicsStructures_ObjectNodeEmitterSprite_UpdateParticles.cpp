namespace GraphicsStructures {

struct ObjectNodeEmitterBlueprint {
    char pad0[0x200];
    unsigned char unk200;
    unsigned char unk201;
    unsigned char unk202;
    char pad1;
    float unk204;
};

class SpriteParticle;

class ObjectNodeEmitter {
public:
    virtual ~ObjectNodeEmitter() {}
    virtual void vf01() {} virtual void vf02() {} virtual void vf03() {} virtual void vf04() {}
    virtual void vf05() {} virtual void vf06() {} virtual void vf07() {} virtual void vf08() {}
    virtual void vf09() {} virtual void vf0A() {} virtual void vf0B() {} virtual void vf0C() {}
    virtual void vf0D() {} virtual void vf0E() {} virtual void vf0F() {} virtual void vf10() {}
    virtual void vf11() {} virtual void vf12() {} virtual void vf13() {} virtual void vf14() {}
    virtual void vf15() {} virtual void vf16() {} virtual void vf17() {} virtual void vf18() {}
    virtual void vf19() {} virtual void vf1A() {} virtual void vf1B() {} virtual void vf1C() {}
    virtual void vf1D() {} virtual void vf1E() {} virtual void vf1F() {} virtual void vf20() {}
    virtual void vf21() {} virtual void vf22() {} virtual void vf23() {} virtual void vf24() {}
    virtual void vf25() {} virtual void vf26() {}
    void UpdateSplats(float dt);
    void SpawnSplat(SpriteParticle* particle);
private:
    int pad0[(0x180 - 4) / 4];
};

class SpriteParticle {
public:
    void UpdateOrientation(void* a, void* params, float dt);
    char pad0[0x20];
    float age;
    float inverseLife;
    char pad1[0x30 - 0x28];
    float flipbookPosition;
    char pad2[0x75 - 0x34];
    unsigned char touchedWorld;
    char pad76[0x80 - 0x76];
};

class PhysicsSpriteParticle : public SpriteParticle {
public:
    void UpdateFromPhysics(void* updateContext, void* emitterParams, float dt);
};

template<class T> class Array {
public:
    T* operator[](unsigned int index);
private:
    int pad[3];
};

template<class T>
class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    virtual ~ObjectNodeEmitterSprite() {}
    virtual unsigned int GetParticleCount();
    void UpdateParticles(void* updateContext, float dt);
    void RemoveParticleSwapLast(unsigned int index, Array<T>* array);
private:
    int pad1[(0x310 - 0x180) / 4];
    ObjectNodeEmitterBlueprint* emitterBlueprint;
    int pad2[(0x330 - 0x314) / 4];
    int unk330[(0x500 - 0x330) / 4];
    Array<T> particles;
};

}

// FUNCTION: 0x005523E0
template<class T>
void GraphicsStructures::ObjectNodeEmitterSprite<T>::UpdateParticles(void* updateContext, float dt)
{
    UpdateSplats(dt);
    float rate = 0.0f;
    ObjectNodeEmitterBlueprint* ep = emitterBlueprint;
    if (ep->unk200 != 0) {
        unsigned int frameCount = ep->unk202 * ep->unk201;
        rate = (ep->unk204 * dt) / (float)frameCount;
    }
    unsigned int count = GetParticleCount();
    unsigned int index = 0;
    if (count > 0) {
        do {
            T* p = particles[index];
            float zero = 0.0f;
            if (p->age >= zero) {
                p->age = p->age + dt;
            }
            bool updateOrientation = false;
            if (p->touchedWorld == 1) {
                SpawnSplat(p);
            removeParticle:
                RemoveParticleSwapLast(index, &particles);
                --index;
                --count;
            } else {
                if (p->age < zero || 1.0 <= p->inverseLife * p->age)
                    goto removeParticle;
                p->UpdateFromPhysics(updateContext, &unk330, dt);
                updateOrientation = true;
            }
            if (updateOrientation) {
                p->UpdateOrientation(updateContext, &unk330, dt);
                p->flipbookPosition += static_cast<const volatile float&>(rate);
            }
            ++index;
        } while (index < count);
    }
}

template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::UpdateParticles(void*, float);
