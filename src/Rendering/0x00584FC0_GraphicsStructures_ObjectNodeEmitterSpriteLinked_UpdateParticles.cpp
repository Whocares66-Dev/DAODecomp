namespace GraphicsStructures {

class SpriteParticle;

class ObjectNodeBase0 {
public:
    virtual ~ObjectNodeBase0() {}
    virtual void Notify0();
};

class IfaceAt4 {
public:
    virtual void Notify4();
};

class IfaceAt8 {
public:
    virtual void Notify8();
};

class IfaceAtC {
public:
    virtual void NotifyC();
};

class ObjectNode : public ObjectNodeBase0, public IfaceAt4, public IfaceAt8, public IfaceAtC {
public:
    virtual ~ObjectNode();
    void ReleaseDrawBatch();
};

class ObjectNodeEmitterSprite : public ObjectNode {
public:
    virtual ~ObjectNodeEmitterSprite();
private:
    int pad0[(0x180 - 0x10) / 4];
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

class PhysicsSpriteParticle : public SpriteParticle {
public:
    void UpdateFromPhysics(void*, void*, float);
};

template<class T>
class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitterSprite, public IfaceAt180 {
public:
    virtual ~ObjectNodeEmitterSpriteLinked();
    void UpdateParticles(void* context, float dt);
    unsigned int NextRingIndex(unsigned int index);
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
