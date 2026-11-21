#include <windows.h>

namespace Physics { class PhysicsScene; }
namespace Graphics { class ISceneInstance; }
namespace GraphicsStructures {

class ObjectNodeEmitter;
class SpriteParticle {
public:
    int pad0[8];
    float unk20, unk24, unk28, unk2C, unk30;
    void InitOrientation(void* updateContext, void* params, float base, float range, void* frame);
};

template<class T> class Array {
public:
    void SetSize(unsigned n);
    T* operator[](unsigned index);
};

class PhysicsSpriteParticle {
public:
    void CreatePhysicsActor(Physics::PhysicsScene* physicsScene, ObjectNodeEmitter* emitter);
};

class ObjectNodeEmitter {
public:
    virtual ~ObjectNodeEmitter();
    virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30();
    virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40();
    virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50();
    virtual void vf54(); virtual void vf58(); virtual void vf5C(); virtual void vf60();
    virtual void vf64(); virtual void vf68(); virtual void vf6C(); virtual void vf70();
    virtual void vf74(); virtual void vf78(); virtual void vf7C(); virtual void vf80();
    virtual void vf84(); virtual void vf88(); virtual void vf8C(); virtual void vf90();
    virtual void vf94(); virtual void vf98();
    virtual unsigned GetParticleCount();
    virtual void vfA0();
    virtual void vfA4();
    void Birth(SpriteParticle* particle, void* position, void* direction, unsigned char flag);
};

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
};

class ObjectNodeEmitterBlueprint {
public:
    char pad0[0x130];
    unsigned char flags130;
    char pad1[0x19c - 0x131];
    float unk19C;
    float unk1A0;
    char pad2[0x203 - 0x1a4];
    unsigned char unk203;
};

}

namespace Graphics {
class ISceneInstance {
public:
    Physics::PhysicsScene* GetPhysicsScene(int unused);
};
}

namespace GraphicsStructures {
extern unsigned ParticleRandomSeedSpawn;
}
extern const double g_randomScale15;
extern const double DAT_00AF7EB0;

namespace GraphicsStructures {

template<class T> class ObjectNodeEmitterSprite;

template<> class ObjectNodeEmitterSprite<SpriteParticle> : public ObjectNodeEmitter {
public:
    void SpawnParticle(void* position, void* direction, void* updateContext, unsigned char flag);
private:
    char pad0[0x154 - 4];
    Object* unk154;
    char pad1[0x310 - 0x158];
    ObjectNodeEmitterBlueprint* unk310;
    char pad2[0x344 - 0x314];
    float unk344;
    float unk348;
    char pad3[0x35c - 0x34c];
    float unk35C;
    float unk360;
    char pad4[0x368 - 0x364];
    float unk368;
    char pad5[0x500 - 0x36c];
    Array<SpriteParticle> particles;
};

}

// FUNCTION: 0x00552AF0
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::SpawnParticle(void* position, void* direction, void* updateContext, unsigned char flag)
{
    unsigned n = GetParticleCount();
    if (n < 0x100) {
        Array<SpriteParticle>* arr = &particles;
        unsigned n2 = GetParticleCount();
        arr->SetSize(n2 + 1);
        unsigned n3 = GetParticleCount();
        SpriteParticle* p = arr->operator[](--n3);
        ObjectNodeEmitterSprite* __restrict self = this;
        unsigned s1 = ParticleRandomSeedSpawn * 0x343fd + 0x269ec3;
        int v1 = (int)((s1 >> 16) & 0x7fff);
        double dv1 = (double)v1;
        float t = (float)(dv1 * 6.103701889514923e-05 - 1.0);
        float fStack = t * unk348 + unk344;
        float zero = 0.0f;
        if (fStack <= zero) {
            fStack = unk344;
        }
        s1 = s1 * 0x343fd + 0x269ec3;
        p->unk24 = 1.0f / fStack;
        p->unk20 = 0.0f;
        int v2 = (int)((s1 >> 16) & 0x7fff);
        s1 = s1 * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpawn = s1;

        SpriteParticle* __restrict spinParticle = p;
        float t2 = (float)((double)v2 * 6.103701889514923e-05 - 1.0);
        spinParticle->unk2C = t2 * self->unk360 + self->unk35C;
        int v3 = (int)((s1 >> 16) & 0x7fff);
        float t3 = (float)((double)v3 * 6.103701889514923e-05 - 1.0);
        p->unk28 = t3 * self->unk368 + 1.0f;
        if (unk310->unk203 != 0) {
            unsigned s4 = s1 * 0x343fd + 0x269ec3;
            ParticleRandomSeedSpawn = s4;
            int v4 = (int)((s4 >> 16) & 0x7fff);
            p->unk30 = (float)((double)v4 * DAT_00AF7EB0);
        } else {
            p->unk30 = 0.0f;
        }
        Birth(p, position, direction, flag);
        if (unk310->flags130 & 1) {
            ((PhysicsSpriteParticle*)p)->CreatePhysicsActor(unk154->vf29()->GetPhysicsScene(0), this);
        }
        p->InitOrientation(updateContext, (char*)this + 0x330, unk310->unk19C, unk310->unk1A0, (char*)this + 0x490);
    }
}


