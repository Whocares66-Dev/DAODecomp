// AddBlock 0x0084A4D0 as master had it: on the pool's old private vector view, because the real ECDynArray form
// leaves the vector's first pointer in eax where the exe has ecx (dev/2026-11-24-cluster-TXL.md). The class below is
// this file's own view of TextureLoadTaskPool (the real one is include/TexManager/TextureLoadTaskPool.h).
#pragma push_macro("Mutex")
#undef Mutex
#include "dao_vc8_intrin.h"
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
#include <xutility>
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
class TextureLoadTask;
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





// From src/Rendering/0x0084A4D0_TexManager_TextureLoadTaskPool_AddBlock.cpp
// FUNCTION: 0x0084A4D0
bool TexManager::TextureLoadTaskPool::AddBlock(unsigned int count)
{
    unsigned int n = count;
    if (count <= 1) {
        n = 1;
    }
    unsigned char* block = (unsigned char*)::operator new(n * 0x48);
    if (block == 0) {
        return false;
    }
    reinterpret_cast<void*&>(count) = (void*)block;
    ((std::vector<void*>&)blocks).push_back(reinterpret_cast<void*&>(count));
    std::vector<unsigned int>& list = (std::vector<unsigned int>&)freeList;
    unsigned int idx = ((const std::vector<unsigned int>&)list).size();
    list.resize(idx + n);
    if (n > 0) {
    count = idx * 4;
    do {
        void** slot;
        if (list.first == 0 || idx >= ((const std::vector<unsigned int>&)list).size()) {
            slot = &std::vector<void*>::s_default;
        } else {
            slot = (void**)list.first;
            _ReadWriteBarrier();
            (char*&)slot += count;
        }
        _ReadWriteBarrier();
        count += 4;
        *slot = (void*)block;
        ++idx;
        block += 0x48;
        --n;
    } while (n != 0);
    }
    return true;
}

