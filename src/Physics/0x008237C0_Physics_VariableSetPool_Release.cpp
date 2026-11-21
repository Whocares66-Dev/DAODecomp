#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Physics {
class PhysicsNxActorVariableSet_Unknown16 {
public:
    virtual ~PhysicsNxActorVariableSet_Unknown16();
};
}

namespace Core {
class Core {
public:
    template<class T> int VectorIndexOf(T* value);
};
}

namespace ECBase {
template<class T> struct ECDynArray : public Core::Core {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    T* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
};
}

namespace Multithreading {


class ScopedLock {
public:
    int pad[2];
    ScopedLock(Mutex* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

namespace Physics {
class VariableSetPool {
public:
    char pad0[0x10];
    ECBase::ECDynArray<PhysicsNxActorVariableSet_Unknown16*> unk10;
    unsigned int unk20;
    Multithreading::Mutex mutex24;

    void Release(void** slot);
};
}

// FUNCTION: 0x008237C0
void Physics::VariableSetPool::Release(void** slot)
{
    unsigned int idx;
    Multithreading::ScopedLock lock(&mutex24, false);
    lock.Lock(-1);
    idx = unk10.VectorIndexOf((unsigned int*)slot);
    if (idx == 0xffffffff)
        return;
    if (idx >= unk20)
        return;
    PhysicsNxActorVariableSet_Unknown16** s = (PhysicsNxActorVariableSet_Unknown16**)slot;
    (*s)->~PhysicsNxActorVariableSet_Unknown16();
    unk20 = unk20 - 1;
    *unk10.At(idx) = *unk10.At(unk20);
    *unk10.At(unk20) = *s;
    *s = 0;
}
