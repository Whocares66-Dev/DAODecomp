#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
};
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
private:
    int unk0;
    int unk4;
};
}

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
    char pad1[0xFF];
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
