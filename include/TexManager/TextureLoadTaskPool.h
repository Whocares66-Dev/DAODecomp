#pragma once
#pragma push_macro("Mutex")
#undef Mutex
#include <intrin.h>
// VC8's SDK and intrin.h declare these intrinsics with different signatures.
#pragma push_macro("_interlockedbittestandset")
#pragma push_macro("_interlockedbittestandreset")
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "Multithreading/Mutex.h"
#pragma pop_macro("_interlockedbittestandreset")
#pragma pop_macro("_interlockedbittestandset")
#include <new>
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase { template<class T> struct ECDynArray { static T s_default; }; }
namespace std {
template<class T> struct vector {
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& at_unchecked(unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return first[n]; }
    T& operator[](unsigned int index) { if (index < size()) return at_unchecked(index); return s_default; }
    T& At(unsigned int i) { if (i < size()) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; } return *(T*)&ECBase::ECDynArray<void*>::s_default; }
    void push_back(const T& value);
    void resize(unsigned int newSize);
    static T s_default;
    int head; T* first; T* last; T* end;
};
}
namespace std {
template<> struct vector<unsigned int> {
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned int size();
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    void resize(unsigned int);
    unsigned int inl_size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline unsigned int& operator[](unsigned int i) { if (!(i < inl_size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline unsigned int& At(unsigned int i) { if (i < inl_size()) return (*this)[i]; return *(unsigned int*)&ECBase::ECDynArray<void*>::s_default; }
    int head; unsigned int* first; unsigned int* last; unsigned int* end;
};
}
class TextureLoadTask { public: TextureLoadTask(); ~TextureLoadTask(); };
namespace TexManager {
class TextureLoadTaskPool {
public:
    TextureLoadTaskPool(unsigned int initialCount);
    ~TextureLoadTaskPool();
    bool AddBlock(unsigned int count);
    void Free(void **ptr);
    void FreeAll();
    void* Alloc();
    void* AllocateTask();
    std::vector<unsigned int> blocks;
    std::vector<void*> freeList;
    int unk20;
    Multithreading::Mutex mutex;
};
}
#pragma pop_macro("Mutex")




