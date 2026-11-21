#include <intrin.h>

namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned bytes);
void __cdecl FxFree(void* memory, unsigned bytes);

struct FxArchive {
    void* stream;
    int mode;
    unsigned GetSDKVersion();
    FxArchive* FUN_00A0E2E0(void* version);
    FxArchive* FUN_00A0E350(unsigned* count);
};

struct FxName {
    int** name;
    ~FxName();
};

void __cdecl FUN_00A0C8B0(FxName* name);
FxArchive* __cdecl FUN_00A09630(FxArchive* archive, FxName* name);

template<class T>
struct FxArray {
    T* data;
    unsigned capacity;
    unsigned size;

    __forceinline FxArray(unsigned n) {
        if (n == 0)
            data = 0;
        else
            data = static_cast<T*>(FxAlloc(n * sizeof(T)));
        capacity = n;
        size = 0;
    }

    void FUN_00A173B0();
    ~FxArray() { FUN_00A173B0(); }
    FxArchive* FUN_00A175C0(FxArchive* ar);
};

template<> void FxArray<FxName>::FUN_00A173B0() {
    FxName* end = data + size;
    for (FxName* p = data; p != end; ++p)
        if (p) p->~FxName();
    FxFree(data, capacity * sizeof(FxName));
    data = 0;
    size = 0;
    capacity = 0;
}

template<class T>
__forceinline void FxSwap(T& left, T& right) {
    T saved = left;
    left = right;
    right = saved;
}

__forceinline void FxSwap(FxName*& left, FxName*& right) {
    FxName* saved = left;
    _WriteBarrier();
    left = right;
    _WriteBarrier();
    right = saved;
}

// Serializes names, replacing the existing array when loading.
// FUNCTION: 0x00A175C0
template<> FxArchive* FxArray<FxName>::FUN_00A175C0(FxArchive* ar) {
    if (ar->GetSDKVersion() < 1700 && (ar->mode == 0 || ar->mode == 1)) {
        unsigned version = 0;
        ar->FUN_00A0E2E0(&version);
    }
    unsigned count = size;
    ar->FUN_00A0E350(&count);
    bool saving = ar->mode == 4 || ar->mode == 2 || ar->mode == 3;
    if (saving) {
        for (unsigned i = 0; i < count; ++i)
            FUN_00A09630(ar, data + i);
    }
    if (!saving) {
        FxArray tmp(count);
        if (count > 0) {
            FxName* name = tmp.data;
            unsigned i = 0;
            do {
                FUN_00A0C8B0(name);
                FUN_00A09630(ar, name);
                ++i;
                ++name;
            } while (i < count);
        }
        FxSwap(data, tmp.data);
        FxSwap(capacity, tmp.capacity);
        unsigned oldSize = size;
        size = count;
        tmp.size = oldSize;
    }
    return ar;
}

} }
