// Candidate for 0x0082C680 Physics::PhysicsScene::SetActorGlobalOrientation.

#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

namespace Multithreading {
class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

namespace std {
template<class T>
class vector {
public:
    int pad[3];
    void push_back(const T& v);
};
}

namespace Physics {

class PhysicsNxActorVariableSetNxQuat {
public:
    virtual void vf00();
    virtual void Dispose();
    NxActor* nxActor;     // +4
    NxQuat q;             // +8..+0x14
    unsigned char flagA;  // +0x18
    bool flagB;           // +0x19
};

template<class T>
class VariableSetPool {
public:
    T* PhysicsNxActorVariableSet();
    void Release(T** slot);
};

class PhysicsScene {
public:
    char pad0[4];
    int mutex;                 // +4
    char pad1[0xa4];           // +8..+0xac
    unsigned char unkAC;       // +0xac
    char pad2[0x23];           // +0xad..+0xd0
    unsigned char unkD0;       // +0xd0
    char pad3[0x33];           // +0xd1..+0x104
    std::vector<unsigned int> vec104;  // +0x104
    char pad4[0x188 - 0x110];  // +0x110..+0x188
    bool muteActorPoseErrors;  // +0x188
    static VariableSetPool<PhysicsNxActorVariableSetNxQuat> s_nxQuatVariableSetPool;
    void SetActorGlobalOrientation(NxActor* nxActor, const NxQuat* quat);
};

// FUNCTION: 0x0082C680
void PhysicsScene::SetActorGlobalOrientation(NxActor* nxActor, const NxQuat* quat)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsNxActorVariableSetNxQuat* set = s_nxQuatVariableSetPool.PhysicsNxActorVariableSet();
    unsigned char a = unkAC;
    bool b = muteActorPoseErrors;
    set->nxActor = nxActor;
    PhysicsNxActorVariableSetNxQuat* tmp = set;
    set->q = *quat;
    set->flagA = a;
    set->flagB = b;
    if (unkD0 == 0) {
        set->Dispose();
        s_nxQuatVariableSetPool.Release(&tmp);
    } else {
        vec104.push_back((unsigned int)set);
    }
}

}
