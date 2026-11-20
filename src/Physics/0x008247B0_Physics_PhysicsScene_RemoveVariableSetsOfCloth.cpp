#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
};

class ScopedLock {
public:
    int pad0[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

namespace Physics {
class IPhysicsVariableSet {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual bool vf10();
    virtual NxCloth* vf14();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
    void RemoveAt(unsigned int index);
};
}

namespace Physics {
class PhysicsScene {
public:
    char pad0[4];
    Multithreading::Mutex mutex;   // +0x04
    char pad1[0xFF];
    ECBase::ECDynArray<IPhysicsVariableSet*> variableSets;  // +0x104
    void ReleaseVariableSet(IPhysicsVariableSet* variableSet);
    void RemoveVariableSetsOfCloth(NxCloth* nxCloth);
};
}

// FUNCTION: 0x008247B0
void Physics::PhysicsScene::RemoveVariableSetsOfCloth(NxCloth* nxCloth)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (int index = variableSets.size() - 1; index >= 0; --index) {
        IPhysicsVariableSet* variableSet = *variableSets.At(index);
        if (variableSet->vf10() && variableSet->vf14() == nxCloth) {
            ReleaseVariableSet(variableSet);
            ((ECBase::ECDynArray<unsigned int>*)&variableSets)->RemoveAt(index);
        }
    }
}
