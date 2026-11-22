#include <windows.h>

// The scene interface carries private, incompatible definitions of these types.
#define wstring SceneWString
#define Vec4 SceneVec4
#define PhysicsScene ScenePhysicsScene
#include "Graphics/ISceneInstance.h"
#undef PhysicsScene
#undef Vec4
#undef wstring

// Supply the two out-of-line member declarations missing from the particle header.
namespace GraphicsStructures { class SpriteParticle; }
#define pad314 pad314[0x358-0x314]; void Birth(SpriteParticle*, void*, void*, unsigned char); typedef char Padding314
#define pad76 pad76[0xA]; void InitOrientation(void*, void*, float, float, void*); typedef char Padding76
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#undef pad76
#undef pad314

namespace GraphicsStructures {
template<class T> class Array {
public:
    void SetSize(unsigned n);
    T* operator[](unsigned index);
};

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
    unsigned GetParticleCount() {
        typedef unsigned (__thiscall *Count)(ObjectNodeEmitter*);
        return (*reinterpret_cast<Count**>(this))[0x9c / 4](this);
    }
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
        float fStack = t * *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x348) + *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x344);
        float zero = 0.0f;
        if (fStack <= zero) {
            fStack = *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x344);
        }
        s1 = s1 * 0x343fd + 0x269ec3;
        *reinterpret_cast<float*>(p->pad20 + 4) = 1.0f / fStack;
        *reinterpret_cast<float*>(p->pad20 + 0) = 0.0f;
        int v2 = (int)((s1 >> 16) & 0x7fff);
        s1 = s1 * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpawn = s1;

        SpriteParticle* __restrict spinParticle = p;
        float t2 = (float)((double)v2 * 6.103701889514923e-05 - 1.0);
        *reinterpret_cast<float*>(spinParticle->pad20 + 12) = t2 * self->unk360 + self->unk35C;
        int v3 = (int)((s1 >> 16) & 0x7fff);
        float t3 = (float)((double)v3 * 6.103701889514923e-05 - 1.0);
        *reinterpret_cast<float*>(p->pad20 + 8) = t3 * self->unk368 + 1.0f;
        if (*reinterpret_cast<unsigned char*>(emitterBlueprint->pad0 + 0x203) != 0) {
            unsigned s4 = s1 * 0x343fd + 0x269ec3;
            ParticleRandomSeedSpawn = s4;
            int v4 = (int)((s4 >> 16) & 0x7fff);
            *reinterpret_cast<float*>(p->pad20 + 16) = (float)((double)v4 * DAT_00AF7EB0);
        } else {
            *reinterpret_cast<float*>(p->pad20 + 16) = 0.0f;
        }
        Birth(p, position, direction, flag);
        if (*reinterpret_cast<unsigned char*>(emitterBlueprint->pad0 + 0x130) & 1) {
            Object* owner = *reinterpret_cast<Object**>(pad0 + 0x154);
            Graphics::IAnimatable* animatable = owner;
            static_cast<PhysicsSpriteParticle*>(p)->CreatePhysicsActor(
                static_cast<Physics::PhysicsScene*>(reinterpret_cast<Graphics::ISceneInstance*>(animatable->vfA4())->GetPhysicsScene(0)), this);
        }
        p->InitOrientation(updateContext, (char*)this + 0x330, *reinterpret_cast<float*>(emitterBlueprint->pad0 + 0x19c), *reinterpret_cast<float*>(emitterBlueprint->pad0 + 0x1a0), (char*)this + 0x490);
    }
}


