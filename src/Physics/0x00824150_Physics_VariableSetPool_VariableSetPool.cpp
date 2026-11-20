#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

namespace ECBase {
template<class T> struct ECDynArray {
    static T s_default;
};
}

void __cdecl operator_delete(void* p);

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    int unkC;
    unsigned int size();
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned int inl_size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int i) {
        if (!(i < inl_size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& At(unsigned int i) {
        if (i < inl_size()) return (*this)[i];
        return *(T*)&ECBase::ECDynArray<void*>::s_default;
    }
};
}

namespace Multithreading {
class Mutex {
public:
    int pad[8];
    ~Mutex();
};
}

namespace Physics {
template<class T> class PhysicsNxActorVariableSet;

template<class T>
class VariableSetPool {
public:
    std::vector<unsigned int> blocks;
    std::vector<unsigned int> records;
    int unk20;
    Multithreading::Mutex mutex;

    ~VariableSetPool();
    void ReleaseAll();
};

// FUNCTION: 0x00824150
template<>
VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::~VariableSetPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (blocks.size() > 0) {
        do {
            operator_delete((void*)blocks.At(i));
            ++i;
        } while (i < blocks.size());
    }
}
}
