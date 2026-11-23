#pragma once
#include <Multithreading/Mutex.h>
#include <Multithreading/ScopedLock.h>
#include <CameraRigBehaviour.h>

#include <vector>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
extern void* DAT_00C355F8;
extern unsigned int DAT_00c33ae4;
void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);

struct Core {
    template<class T> unsigned int VectorIndexOf(T* value);
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int pad0;
    T* first;
    T* last;
    T* end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T* operator[](unsigned int index) {
        if (index < size()) {
            if (!(index < size())) _invalid_parameter_noinfo();
            return first + index;
        }
        return &s_default;
    }
    T& Checked(unsigned int index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return first[index];
    }
    void* At(unsigned int index) {
        if (index < size()) return &Checked(index);
        return &s_default;
    }
    __forceinline void AtOffset(unsigned int idx, const volatile unsigned int& off, T*& result) {
        if (idx < size()) {
            result = first;
            _ReadWriteBarrier();
            result = (T*)((char*)result + off);
        } else result = &s_default;
    }
};
}

// Keep these library operations out of line, as in the executable.
template<> std::vector<void*>::vector(size_type);
template<> std::vector<unsigned int>::vector(size_type);
template<> std::vector<void*>::~vector() throw();
template<> std::vector<unsigned int>::~vector() throw();
template<> void std::vector<void*>::push_back(void* const&);
template<> void std::vector<unsigned int>::push_back(const unsigned int&);
template<> void std::vector<unsigned int>::resize(size_type);
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

template<int N> class ChunkPool {
public:
    ChunkPool(unsigned int count);
    ~ChunkPool();
    bool Grow(unsigned int count);
    void Release(unsigned int* value);
    void ReleaseAll();
    void* Acquire();
    void* AcquireAndInit();
    std::vector<void*> chunks; // +0x00
    std::vector<unsigned int> records; // +0x10
    unsigned int usedCount; // +0x20
    Multithreading::Mutex mutex; // +0x24, sizeof = 0x44
};

// The 8-byte pool constructor is inlined into LockedQueue's constructor.
template<> __forceinline ChunkPool<8>::ChunkPool(unsigned int count)
    : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (count > 0) Grow(count);
}
