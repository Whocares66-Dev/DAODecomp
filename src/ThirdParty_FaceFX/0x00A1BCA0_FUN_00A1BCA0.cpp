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

struct FxItem {
    int unk0[18];
};

void __cdecl FUN_00A1B9C0_Construct(FxItem* key);
FxArchive* __cdecl FUN_00A1B870(FxArchive* archive, FxItem* key);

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

    void FUN_00A1BA10();
    ~FxArray() { FUN_00A1BA10(); }
    FxArchive* FUN_00A1BCA0(FxArchive* ar);
};

void __fastcall FUN_00A1B4A0(FxItem*);

template<> void FxArray<FxItem>::FUN_00A1BA10() {
    FxItem* end = data + size;
    for (FxItem* p = data; p != end; ++p)
        if (p) FUN_00A1B4A0(p);
    FxFree(data, capacity * sizeof(FxItem));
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

__forceinline void FxSwap(FxItem*& left, FxItem*& right) {
    FxItem* saved = left;
    _WriteBarrier();
    left = right;
    _WriteBarrier();
    right = saved;
}

// Serializes the elements, replacing the existing array when loading.
// FUNCTION: 0x00A1BCA0
template<> FxArchive* FxArray<FxItem>::FUN_00A1BCA0(FxArchive* ar) {
    if (ar->GetSDKVersion() < 1700 && (ar->mode == 0 || ar->mode == 1)) {
        unsigned version = 0;
        ar->FUN_00A0E2E0(&version);
    }
    unsigned count = size;
    ar->FUN_00A0E350(&count);
    bool saving = ar->mode == 4 || ar->mode == 2 || ar->mode == 3;
    if (saving) {
        for (unsigned i = 0; i < count; ++i)
            FUN_00A1B870(ar, data + i);
    }
    if (!saving) {
        FxArray tmp(count);
        if (count > 0) {
            FxItem* key = tmp.data;
            unsigned i = 0;
            do {
                FUN_00A1B9C0_Construct(key);
                FUN_00A1B870(ar, key);
                ++i;
                ++key;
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

