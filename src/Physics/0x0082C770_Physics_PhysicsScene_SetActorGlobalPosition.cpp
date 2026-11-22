#define NOMINMAX
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
// Keep the repository stand-in from shadowing the PhysX SDK type.
#define NxMat34 DAO_Excluded_NxMat34
#include <NxMat34.h>
#undef NxMat34
#include <NxPhysics.h>

namespace Physics {
template<class T> class PhysicsNxActorVariableSet {
public:
    virtual void vf00();
    virtual void vf04();
    NxActor* nxActor;
    float px;
    float py;
    float pz;
    unsigned char flagA;
    unsigned char flagB;
};

template<class T> class VariableSetPool {
public:
    T* Acquire();
    void Release(T** slot);
};

namespace std {
template<class T> struct vector {
    int pad[4];
    void push_back(T* v);
};
}

class PhysicsScene {
public:
    int pad0;
    int mutexStorage[0x2a];
    unsigned char unkAC;
    char padAD[0x23];
    bool unkD0;
    char padD1[0x104 - 0xd1];
    std::vector<unsigned int> unk104;
    char pad114[0x188 - 0x114];
    bool muteActorPoseErrors;
    static VariableSetPool<PhysicsNxActorVariableSet<NxVec3> > s_nxVec3VariableSetPool;
    void SetActorGlobalPosition(NxActor* nxActor, const NxVec3* vec3);
};

}

// FUNCTION: 0x0082C770
void Physics::PhysicsScene::SetActorGlobalPosition(NxActor* nxActor, const NxVec3* vec3)
{
    Multithreading::ScopedLock guard(&mutexStorage, false);
    guard.Lock(-1);
    PhysicsNxActorVariableSet<NxVec3>* set = s_nxVec3VariableSetPool.Acquire();
    unsigned char a = *(volatile unsigned char*)&unkAC;
    bool b = *(volatile bool*)&muteActorPoseErrors;
    set->nxActor = nxActor;
    PhysicsNxActorVariableSet<NxVec3>* released = set;
    const float* v = (const float*)vec3;
    set->px = v[0];
    set->py = v[1];
    set->pz = v[2];
    *(volatile unsigned char*)&set->flagA = a;
    *(volatile bool*)&set->flagB = b;
    if (!unkD0) {
        set->vf04();
        s_nxVec3VariableSetPool.Release(&released);
    } else {
        nxActor = (NxActor*)set;
        unk104.push_back((unsigned int*)&nxActor);
    }
}


