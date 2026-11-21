#include <new>
struct FaceFXRefObject;
struct FaceFXRefPtr { FaceFXRefObject* ptr; FaceFXRefPtr(const FaceFXRefPtr&); ~FaceFXRefPtr(); };
struct FaceFXValue { FaceFXRefPtr ptr; float value; };
void FUN_00A10880(FaceFXValue*, const FaceFXValue*);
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
    void FUN_00A109D0(const T& value);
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

// Appends a link-function parameter, copying the existing parameters if the array grows.
// FUNCTION: 0x00A109D0
template<> void FxArray<FaceFXValue>::FUN_00A109D0(const FaceFXValue& value) {
    if (size >= capacity) {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArray temp(newCapacity);
        while (temp.size < size) {
            const FaceFXValue* source = data + temp.size;
            FaceFXValue* destination = temp.data + temp.size;
            new (destination) FaceFXValue(*source);
            ++temp.size;
        }
        FUN_00A10880(temp.data + temp.size, &value);
        ++temp.size;
        Swap(data, temp.data);
        Swap(capacity, temp.capacity);
        Swap(size, temp.size);
    } else {
        FUN_00A10880(data + size, &value);
        ++size;
    }
}
}}
