#include <new>
struct FaceFXRefObject;
struct FaceFXRefPtr { FaceFXRefObject* ptr; FaceFXRefPtr(const FaceFXRefPtr&); ~FaceFXRefPtr(); };
struct FaceFXValue { FaceFXRefPtr ptr; float value; };
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
template<class T> struct FxArray;
void __fastcall FUN_00A0CCF0(FxArray<FaceFXValue>*);

template<class T> struct FxArray {
    T* data;
    unsigned capacity;
    unsigned size;

    explicit FxArray(unsigned n) {
        if (n == 0) data = 0;
        else data = static_cast<T*>(FxAlloc(n * sizeof(T)));
        capacity = n;
        size = 0;
    }
    ~FxArray() { FUN_00A0CCF0(this); }
    void FUN_00A108E0_Grow(unsigned n);
};

void FxFree(void*, unsigned);
__declspec(noinline) void __fastcall FUN_00A0CCF0(FxArray<FaceFXValue>* array) {
    FaceFXValue* end = array->data + array->size;
    for (FaceFXValue* p = array->data; p != end; ++p) {
        if (p) p->~FaceFXValue();
    }
    FxFree(array->data, array->capacity * sizeof(FaceFXValue));
    array->data = 0;
    array->size = array->capacity = 0;
}

template<class T> __forceinline void Swap(T& lhs, T& rhs) {
    T old = lhs;
    lhs = rhs;
    rhs = old;
}

// Grows the link function's parameter array and copy-constructs its name/value pairs.
// FUNCTION: 0x00A108E0
template<> void FxArray<FaceFXValue>::FUN_00A108E0_Grow(unsigned n) {
    if (n > capacity) {
        FxArray temp(n);
        while (temp.size < size) {
            const FaceFXValue* source = data + temp.size;
            FaceFXValue* destination = temp.data + temp.size;
            new (destination) FaceFXValue(*source);
            ++temp.size;
        }
        Swap(data, temp.data);
        Swap(capacity, temp.capacity);
        Swap(size, temp.size);
    }
}
}}
