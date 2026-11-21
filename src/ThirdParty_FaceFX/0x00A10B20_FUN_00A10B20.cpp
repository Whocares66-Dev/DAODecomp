#include <intrin.h>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*, unsigned int);
}}
struct FxArrayStorage {
    int* data;
    unsigned capacity;
    unsigned count;
    void FUN_00A10B20(unsigned n);
};
// Grows the array allocation and copies its existing elements.
// FUNCTION: 0x00A10B20
void FxArrayStorage::FUN_00A10B20(unsigned n) {
    if (n > capacity) {
        FxArrayStorage temp;
        int*& p = temp.data;
        if (!n) p = 0;
        else p = (int*)OC3Ent::Face::FxAlloc(n * 4);
        unsigned& i = temp.count;
        i = 0;
        for (; i < count; ++i) {
            int* dest = (int*)((char*)p + i * 4);
            if (dest) *dest = data[i];
        }
        int* old = data;
        data = p;
        unsigned oldCapacity = capacity;
        capacity = n;
        _ReadWriteBarrier();
        count = i;
        OC3Ent::Face::FxFree(old, oldCapacity * 4);
    }
}

