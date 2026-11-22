#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)

struct PointerArray {
    GFxResource** data;
    unsigned size;
    void FUN_00918730(unsigned);
    void FUN_00918E10(const PointerArray& other);
};
// Copies resource pointers, retaining each incoming resource and releasing the old one.
// FUNCTION: 0x00918E10
void PointerArray::FUN_00918E10(const PointerArray& other) {
    FUN_00918730(other.size);
    for (unsigned i = 0; i < size; ++i) {
        GFxResource** src = &other.data[i];
        GFxResource** dst = &data[i];
        if (*src) reinterpret_cast<GRefCountBaseImpl*>(*src)->AddRef();
        if (*dst) (*dst)->Release();
        *dst = *src;
    }
}
