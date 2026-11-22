#include <new>

namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned bytes);
void __cdecl FxFree(void* data, unsigned bytes);

}}

// The copy constructor at 0x00A1B720 operates on one 72-byte array element.
struct FxObject {
    int unk0[18];
    FxObject(const FxObject&);
};

void __fastcall FUN_00A1B4A0(FxObject* element);

namespace OC3Ent { namespace Face {

template<class T> struct FxArray;
void __fastcall FUN_00A1BA10(FxArray<FxObject>* array);

template<class T> struct FxArray {
    T* data;
    unsigned capacity;
    unsigned count;

    explicit FxArray(unsigned n) {
        T* storage;
        if (n == 0) {
            storage = 0;
        } else {
            storage = static_cast<T*>(FxAlloc(n * sizeof(T)));
        }
        data = storage;
        capacity = n;
        count = 0;
    }

    ~FxArray() { FUN_00A1BA10(this); }
    void FUN_00A1BA70(unsigned n);
};

void __fastcall FUN_00A1BA10(FxArray<FxObject>* array) {
    FxObject* end = array->data + array->count;
    for (FxObject* p = array->data; p != end; ++p) {
        if (p) FUN_00A1B4A0(p);
    }
    FxFree(array->data, array->capacity * sizeof(FxObject));
    array->data = 0;
    array->count = 0;
    array->capacity = 0;
}

template<class T> __forceinline void Swap(T& lhs, T& rhs) {
    T previous = lhs;
    lhs = rhs;
    rhs = previous;
}

// Grows the array while preserving its live elements.
// FUNCTION: 0x00A1BA70
template<> void FxArray<FxObject>::FUN_00A1BA70(unsigned n) {
    if (n > capacity) {
        FxArray temp(n);
        while (temp.count < count) {
            const FxObject* source = data + temp.count;
            FxObject* destination = temp.data + temp.count;
            new (destination) FxObject(*source);
            ++temp.count;
        }
        Swap(data, temp.data);
        Swap(capacity, temp.capacity);
        Swap(count, temp.count);
    }
}
}}
