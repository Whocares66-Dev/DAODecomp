namespace Physics { class PhysicsScene; }
namespace Graphics {
class ISceneInstance {
public:
    Physics::PhysicsScene* GetPhysicsScene(int unused);
};
}

namespace GraphicsStructures {

class SpriteParticle {
public:
    void InitOrientation(void* a, void* params, float base, float range, void* frame);
    char pad0[0x20];
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
};

class ObjectNodeEmitter;
class PhysicsSpriteParticle : public SpriteParticle {
public:
    void CreatePhysicsActor(Physics::PhysicsScene* scene, ObjectNodeEmitter* emitter);
};

template<class T>
class Array {
public:
    void SetSize(unsigned n);
    T* operator[](unsigned i);
};

class Object {
public:
    virtual ~Object() {}
    virtual void v1() {} virtual void v2() {} virtual void v3() {} virtual void v4() {}
    virtual void v5() {} virtual void v6() {} virtual void v7() {} virtual void v8() {}
    virtual void v9() {} virtual void v10() {} virtual void v11() {} virtual void v12() {}
    virtual void v13() {} virtual void v14() {} virtual void v15() {} virtual void v16() {}
    virtual void v17() {} virtual void v18() {} virtual void v19() {} virtual void v20() {}
    virtual void v21() {} virtual void v22() {} virtual void v23() {} virtual void v24() {}
    virtual void v25() {} virtual void v26() {} virtual void v27() {} virtual void v28() {}
    virtual void v29() {} virtual void v30() {} virtual void v31() {} virtual void v32() {}
    virtual void v33() {} virtual void v34() {} virtual void v35() {} virtual void v36() {}
    virtual void v37() {} virtual void v38() {} virtual void v39() {} virtual void v40() {}
    virtual Graphics::ISceneInstance* GetSceneInst();
};

class ObjectNodeEmitterBlueprint {
public:
    char pad0[0x130];
    unsigned char flags130;
    char pad1[0x19c - 0x131];
    float f19c;
    float f1a0;
    char pad2[0x203 - 0x1a4];
    unsigned char flags203;
};

class ObjectNodeEmitter {
public:
    virtual ~ObjectNodeEmitter() {}
    virtual void v1() {} virtual void v2() {} virtual void v3() {} virtual void v4() {}
    virtual void v5() {} virtual void v6() {} virtual void v7() {} virtual void v8() {}
    virtual void v9() {} virtual void v10() {} virtual void v11() {} virtual void v12() {}
    virtual void v13() {} virtual void v14() {} virtual void v15() {} virtual void v16() {}
    virtual void v17() {} virtual void v18() {} virtual void v19() {} virtual void v20() {}
    virtual void v21() {} virtual void v22() {} virtual void v23() {} virtual void v24() {}
    virtual void v25() {} virtual void v26() {} virtual void v27() {} virtual void v28() {}
    virtual void v29() {} virtual void v30() {} virtual void v31() {} virtual void v32() {}
    virtual void v33() {} virtual void v34() {} virtual void v35() {} virtual void v36() {}
    virtual void v37() {} virtual void v38() {}
    virtual unsigned GetCount();
    void Birth(void* p, void* position, void* direction, unsigned flag);
};

template<class T>
class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    void SpawnParticle(void* position, void* direction, void* updateContext, unsigned flag);
private:
    char pad0[0x154 - 4];
    Object* unk154;
    char pad1[0x310 - 0x158];
    ObjectNodeEmitterBlueprint* unk310;
    char pad2[0x344 - 0x314];
    float unk344;
    float unk348;
    char pad4[0x35c - 0x34c];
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
    if (GetCount() < 0x100) {
        particles.SetSize(GetCount() + 1);
        PhysicsSpriteParticle* p = particles[GetCount() - 1];
        ObjectNodeEmitterSprite<PhysicsSpriteParticle>* __restrict self = this;
        unsigned seed1 = ParticleRandomSeedSpawn * 0x343fd + 0x269ec3;
        double sc = 6.103701889514923e-05;
        float t = (float)(int)((seed1 >> 16) & 0x7fff) * sc - 1.0;
        float fStack = t * unk348 + unk344;
        if (fStack <= 0.0f) {
            fStack = unk344;
        }
        seed1 = seed1 * 0x343fd + 0x269ec3;
        p->unk24 = 1.0f / fStack;
        p->unk20 = 0.0f;
        PhysicsSpriteParticle* __restrict spinParticle = p;
        unsigned seed2 = (seed1 >> 16) & 0x7fff; seed1 = seed1 * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpawn = seed1;
        float t2 = (float)(int)seed2 * sc - 1.0;
        spinParticle->unk2c = t2 * self->unk360 + self->unk35c;
        float t3 = (float)(int)((seed1 >> 16) & 0x7fff) * sc - 1.0;
        p->unk28 = t3 * unk368 + 1.0f;
        
        if (unk310->flags203 != 0) {
            unsigned seed4 = seed1 * 0x343fd + 0x269ec3;
            ParticleRandomSeedSpawn = seed4;
            p->unk30 = (float)(int)((seed4 >> 16) & 0x7fff) * 3.0518509447574615e-05;
        } else { p->unk30 = 0.0f; }
        Birth(p, position, direction, flag);
        if (unk310->flags130 & 1) {
            p->CreatePhysicsActor(unk154->GetSceneInst()->GetPhysicsScene(0), this);
        }
        p->InitOrientation(updateContext, (char*)this + 0x330, unk310->f19c, unk310->f1a0, &unk490);
    }
}



