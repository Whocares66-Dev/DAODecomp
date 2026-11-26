#include <OC3Ent/Face/FxLinkFn.h>

namespace OC3Ent { namespace Face {
void __cdecl FxFree(void* p, unsigned int size);

template<>
__forceinline FxArray<FxLinkFn*>::~FxArray()
{
    FxFree(data, capacity * sizeof(FxLinkFn*));
    data = 0;
    count = 0;
    capacity = 0;
}
} }

typedef OC3Ent::Face::FxLinkFn FxLinkFn;
typedef OC3Ent::Face::FxArray<FxLinkFn*> FxLinkFnArray;

extern FxLinkFnArray* DAT_00C4BD70;

template<class T>
__forceinline void FxSwapVal(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template<class T>
__forceinline void FxClearArray(OC3Ent::Face::FxArray<T>& arr)
{
    OC3Ent::Face::FxArray<T> empty;
    empty.data = 0;
    empty.capacity = 0;
    empty.count = 0;
    FxSwapVal(arr.data, empty.data);
    FxSwapVal(arr.capacity, empty.capacity);
    FxSwapVal(arr.count, empty.count);
}

template<class T> __forceinline void FxDestroy(T* p) { if (p) p->~T(); }

// Releases all registered FxLinkFn objects and frees the global array.
// FUNCTION: 0x00A12960
void FUN_00A12960()
{
    if (DAT_00C4BD70)
    {
        unsigned int num = DAT_00C4BD70->count;
        for (unsigned int i = 0; i < num; ++i)
        {
            FxLinkFn* obj = DAT_00C4BD70->data[i];
            if (obj)
            {
                delete obj;
            }
        }
        FxClearArray(*DAT_00C4BD70);
        FxDestroy(DAT_00C4BD70);
        OC3Ent::Face::FxFree(DAT_00C4BD70, sizeof(FxLinkFnArray));
        DAT_00C4BD70 = 0;
    }
}
