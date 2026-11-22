#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

namespace Physics {
void __cdecl DestroyActorUserRecord(void* actor);

class PhysicsParticleActor : public Graphics::IMemoryFootprint {
public:
    virtual ~PhysicsParticleActor();
    virtual void GetMemoryFootprint(int*, int*);
    void* unk4;
    void* unk8;
    int unkC;
    int unk10;
    int unk14;
};
}

// FUNCTION: 0x008199B0
Physics::PhysicsParticleActor::~PhysicsParticleActor()
{
    if (unk4 != 0) {
        void* actor = unk8;
        if (actor != 0) {
            if (*((int*)actor + 1) != 0) {
                DestroyActorUserRecord(actor);
            }
            void* inner = *(void**)((char*)unk4 + 0x24);
            typedef void (__thiscall *Fn)(void*, void*);
            int* vt = *(int**)inner;
            ((Fn)vt[8])(inner, unk8);
        }
    }
    unk4 = 0;
    unk8 = 0;
    unk14 = 0;
}
