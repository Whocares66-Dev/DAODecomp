#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
// Isolate the repository declaration before loading the PhysX SDK.
#define NxMat34 DAO_Excluded_NxMat34
#include <NxMat34.h>
#undef NxMat34
#include "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h"
#include <NxPhysics.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Physics {
class IPhysicsVariableSet {
public:
    virtual void vf00();
    virtual void vf04();
    virtual bool vf08();
    virtual NxActor* vf0C();
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    void RemoveAt(unsigned int index);
    unsigned int Size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < Size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* At(unsigned int i) {
        if (i < Size()) return &(*this)[i];
        return &s_default;
    }
};
}

namespace Physics {
class PhysicsScene {
public:
    virtual void Step();
    Multithreading::Mutex mutex;
    char pad1[0xE0];
    ECBase::ECDynArray<IPhysicsVariableSet*> variableSets;
    void ReleaseVariableSet(IPhysicsVariableSet* variableSet);
    void RemoveVariableSetsOfActor(NxActor* nxActor);
};
}

// FUNCTION: 0x008246C0
void Physics::PhysicsScene::RemoveVariableSetsOfActor(NxActor* nxActor)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (int i = variableSets.Size() - 1; i >= 0; --i) {
        IPhysicsVariableSet* variableSet = *variableSets.At(i);
        if (variableSet->vf08() && variableSet->vf0C() == nxActor) {
            ReleaseVariableSet(variableSet);
            variableSets.RemoveAt(i);
        }
    }
}
