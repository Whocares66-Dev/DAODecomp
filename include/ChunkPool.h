#pragma once
#include <Multithreading/Mutex.h>
#include <Multithreading/ScopedLock.h>
#include <CameraRigBehaviour.h>

extern "C" void __cdecl _invalid_parameter_noinfo();
extern "C" void _ReadWriteBarrier();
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

namespace std {
template<class T> class vector {
public:
    ECBase::ECDynArray<T> items;
    vector(unsigned int count);
    void push_back(const T& value);
    void resize(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned int size();
    unsigned int size() const { return items.first == 0 ? 0 : (unsigned int)(items.last - items.first); }
    T& operator[](unsigned int i) { if (!(i < items.size())) _invalid_parameter_noinfo(); return items.first[i]; }
    T* GetAt(unsigned int i) { if (i < items.size()) return &(*this)[i]; return (T*)&DAT_00C355F8; }
    T* At(unsigned int i) { if (i < items.size()) return &(*this)[i]; return &ECBase::ECDynArray<T>::s_default; }
    T& Ref(unsigned int i) { if (i < items.size()) return (*this)[i]; return (T&)DAT_00c33ae4; }
};
}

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
