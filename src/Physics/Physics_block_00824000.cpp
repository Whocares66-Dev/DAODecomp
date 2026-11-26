#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)

namespace Physics {
class Physics {
public:
    void ReserveContactVector(unsigned int n);
    void FUN_00824BA0(unsigned int n);
    int unk0;
    int unk4;
    int unk8;
};
}

void __cdecl operator delete(void*);

class NXU_userNotify {
public:
    virtual ~NXU_userNotify();
};

namespace Physics {
class UserDataEncoder : public NXU_userNotify {
public:
    virtual ~UserDataEncoder();
    UserDataEncoder* ScalarDelete(unsigned char flags);
};
}

struct NxQuat;

namespace Multithreading {



}

namespace Physics {
template<class T> class PhysicsNxActorVariableSet;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T* At(unsigned int index);
    T* Get(unsigned int i) {
        if (i < size()) return &(*this)[i];
        return &s_default;
    }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
};
}

namespace Physics {
template<class T>
class VariableSetPool {
public:
    typedef T* Elem;
    int pad0[4];
    ECBase::ECDynArray<Elem> unk10;
    unsigned int unk20;
    Multithreading::Mutex mutex24;
    bool Grow(unsigned int count);
    void* Allocate();
};
}

// From src/Physics/0x00825E90_Physics_ReserveContactVector.cpp
// FUNCTION: 0x00825E90
void Physics::Physics::ReserveContactVector(unsigned int n)
{
    unsigned int cnt;
    if (unk4 == 0) {
        cnt = 0;
    } else {
        cnt = (unsigned int)((unk8 - unk4) >> 5);
    }
    if (n > cnt) {
        FUN_00824BA0(n);
    }
}

// From src/Physics/0x00827030_Physics_UserDataEncoder_scalardeletingdestructor.cpp
// FUNCTION: 0x00827030
Physics::UserDataEncoder* Physics::UserDataEncoder::ScalarDelete(unsigned char flags)
{
    this->UserDataEncoder::~UserDataEncoder();
    if (flags & 1)
        operator delete(this);
    return this;
}

// From src/Physics/0x00827EC0_Physics_VariableSetPool_Allocate.cpp
// FUNCTION: 0x00827EC0
template<>
void* Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxQuat> >::Allocate()
{
    Elem result = 0;
    Multithreading::ScopedLock lock(&mutex24, false);
    if (lock.Lock(-1)) {
        unsigned int count = unk10.size();
        unsigned int idx = unk20;
        if (idx < count) {
            unk20 = idx + 1;
            result = *unk10.Get(idx);
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (Grow(count)) {
                idx = unk20;
                unk20 = idx + 1;
                result = *unk10.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}
