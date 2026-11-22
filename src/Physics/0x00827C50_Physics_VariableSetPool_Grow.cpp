#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);
extern "C" void __cdecl _invalid_parameter_noinfo();

#ifndef WIN32
#define WIN32
#endif
#include "NxMat34.h"

class NxActor;

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    int size() const { return _Myfirst == 0 ? 0 : (int)(_Mylast - _Myfirst); }
    void resize(unsigned int newSize);
    void push_back(const T& value);
    int pad0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
}

namespace Physics {
template<class T> class PhysicsNxActorVariableSet {
public:
    virtual ~PhysicsNxActorVariableSet();
    NxActor* unk4;
    T value;
    bool unk38;
    bool unk39;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned int i) {
        if (!(i < (unsigned int)size())) _invalid_parameter_noinfo();
        return _Myfirst[i];
    }
    T* At(unsigned int i) {
        if (i < (unsigned int)size()) return &(*this)[i];
        return &s_default;
    }
};
}

namespace Physics {
template<class T> class VariableSetPool {
public:
    VariableSetPool(unsigned int capacity);
    bool Grow(unsigned int count);
    std::vector<void*> unk00;
    ECBase::ECDynArray<T*> unk10;
    int unk20;
    Multithreading::Mutex mutex24;
};
}

// FUNCTION: 0x00827C50
template<> bool Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxMat34> >::Grow(unsigned int count)
{
    unsigned int n = count;
    if (count <= 1) {
        n = 1;
    }
    PhysicsNxActorVariableSet<NxMat34>* p = (PhysicsNxActorVariableSet<NxMat34>*)operator_new(n * sizeof(PhysicsNxActorVariableSet<NxMat34>));
    if (p == 0) {
        return false;
    }
    unk00.push_back((void*)p);
    ECBase::ECDynArray<PhysicsNxActorVariableSet<NxMat34>*>& v = unk10;
    unsigned int used = (unsigned int)v.size();
    v.resize(used + n);
    for (unsigned int i = 0; i < n; ++i) {
        *v.At(used + i) = &p[i];
    }
    return true;
}
