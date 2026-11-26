// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new>

namespace OC3Ent {
namespace Face {
void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*, unsigned int);
}
}

struct FxElem48 {
    int d[12];
};

template<class T> __forceinline void FxConstruct(T* dest, const T& source) {
    new (dest) T(source);
}

template<class T> __forceinline void FxSwapValues(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

struct FxArray48 {
    FxElem48* data;
    unsigned int capacity;
    unsigned int count;

    __forceinline FxArray48(unsigned int newCap) {
        capacity = newCap;
        if (!newCap) {
            data = 0;
        } else {
            data = (FxElem48*)OC3Ent::Face::FxAlloc(newCap * sizeof(FxElem48));
        }
        count = 0;
    }

    __forceinline ~FxArray48() {
        OC3Ent::Face::FxFree(data, capacity * sizeof(FxElem48));
    }

    __forceinline void Swap(FxArray48& other) {
        FxSwapValues(data, other.data);
        FxSwapValues(capacity, other.capacity);
        FxSwapValues(count, other.count);
    }

    void FUN_00A0BE50(unsigned int newCap);
};

// Reserves capacity for at least newCap 48-byte elements.
// FUNCTION: 0x00A0BE50
void FxArray48::FUN_00A0BE50(unsigned int newCap) {
    if (newCap > capacity) {
        FxArray48 temp(newCap);
        for (; temp.count < count; ++temp.count) {
            FxConstruct(temp.data + temp.count, data[temp.count]);
        }
        Swap(temp);
    }
}
