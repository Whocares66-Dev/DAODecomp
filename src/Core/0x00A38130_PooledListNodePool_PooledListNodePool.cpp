#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T> struct ECDynArray { static T s_default; };
}
void operator_delete(void* p);
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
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

}
class PooledListNodePool {
public:
    std::vector<unsigned int> nodes;
    std::vector<unsigned int> freeList;
    int unk20;
    Multithreading::Mutex lock;
    ~PooledListNodePool();
    void FreeAll();
};
// FUNCTION: 0x00A38130
PooledListNodePool::~PooledListNodePool()
{
    FreeAll();
    unsigned int i = 0;
    if (nodes.size() > 0) {
        do {
            operator_delete((void*)nodes.At(i));
            ++i;
        } while (i < nodes.size());
    }
}
