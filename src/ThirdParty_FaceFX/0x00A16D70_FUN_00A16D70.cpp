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

struct CurveKey {
    float time, value, slopeIn, slopeOut;
    unsigned unk10;
    ~CurveKey();
};

void __cdecl FUN_00A16840(CurveKey* key);
FxArchive* __cdecl FUN_00A1C620(FxArchive* archive, CurveKey* key);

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

    void FUN_00A16C50();
    ~FxArray() { FUN_00A16C50(); }
    FxArchive* FUN_00A16D70(FxArchive* ar);
};

template<> void FxArray<CurveKey>::FUN_00A16C50() {
    CurveKey* end = data + size;
    for (CurveKey* p = data; p != end; ++p)
        if (p) p->~CurveKey();
    FxFree(data, capacity * sizeof(CurveKey));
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

__forceinline void FxSwap(CurveKey*& left, CurveKey*& right) {
    CurveKey* saved = left;
    _WriteBarrier();
    left = right;
    _WriteBarrier();
    right = saved;
}

// Serializes animation curve keys, replacing the existing array when loading.
// FUNCTION: 0x00A16D70
template<> FxArchive* FxArray<CurveKey>::FUN_00A16D70(FxArchive* ar) {
    if (ar->GetSDKVersion() < 1700 && (ar->mode == 0 || ar->mode == 1)) {
        unsigned version = 0;
        ar->FUN_00A0E2E0(&version);
    }
    unsigned count = size;
    ar->FUN_00A0E350(&count);
    bool saving = ar->mode == 4 || ar->mode == 2 || ar->mode == 3;
    if (saving) {
        for (unsigned i = 0; i < count; ++i)
            FUN_00A1C620(ar, data + i);
    }
    if (!saving) {
        FxArray tmp(count);
        if (count > 0) {
            CurveKey* key = tmp.data;
            unsigned i = 0;
            do {
                FUN_00A16840(key);
                FUN_00A1C620(ar, key);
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

