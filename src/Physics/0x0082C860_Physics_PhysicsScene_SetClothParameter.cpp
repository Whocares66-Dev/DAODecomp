#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
};
}

namespace Multithreading {
class ScopedLock {
public:
    int unk0;
    int unk4;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

namespace Physics {
template<class T> class PhysicsNxClothVariableSet {
public:
    virtual void vf00();
    virtual void vf04();
    NxCloth* nxCloth;
    T value;
    int parameter;
};

template<class T> class VariableSetPool {
public:
    T* Acquire();
    void Release(T** slot);
};

class PhysicsScene {
public:
    char pad0[4];
    char mutexStorage[0xcc];
    bool unkD0;
    char pad1[0x104 - 0xd1];
    std::vector<unsigned int> clothHandles;
    static VariableSetPool<PhysicsNxClothVariableSet<float> > s_nxClothFloatVariableSetPool;
    void SetClothParameter(NxCloth* nxCloth, float value, int parameter);
};
}

// FUNCTION: 0x0082C860
void Physics::PhysicsScene::SetClothParameter(NxCloth* nxCloth, float value, int parameter)
{
    Multithreading::ScopedLock lock(&mutexStorage, false);
    lock.Lock(-1);
    PhysicsNxClothVariableSet<float>* p = s_nxClothFloatVariableSetPool.Acquire();
    p->nxCloth = nxCloth;
    p->value = value;
    p->parameter = parameter;
    PhysicsNxClothVariableSet<float>* slot = p;
    if (!unkD0) {
        p->vf04();
        s_nxClothFloatVariableSetPool.Release(&slot);
    } else {
        nxCloth = reinterpret_cast<NxCloth*>(p);
        clothHandles.push_back(*(unsigned int*)&nxCloth);
    }
}

