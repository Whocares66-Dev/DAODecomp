#include <new>
// The Windows headers and the CRT declare these intrinsics with different signatures.
#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include "GFxLineStyle.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
struct LineStylePlacement {};
__forceinline void* operator new(size_t, void* p, LineStylePlacement) throw() { return p; }
class GFxArrayData {
public:
    GFxLineStyle* data;
    unsigned size;
    unsigned capacity;
    void FUN_00946FD0(unsigned);
    void FUN_00947970(unsigned);
    __forceinline void ClearAllocation() {
        unsigned flags = capacity >> 30;
        if (flags) {
            if ((unsigned char)(flags >> 1) & 1) {
                if ((capacity & 0x3fffffff) > 0) return;
            }
            if ((unsigned char&)flags & 1) return;
        }
        capacity &= 0xc0000000;
        _ReadWriteBarrier();
        if (data) GMemory::Free(data);
        data = 0;
    }
};
// Resizes the array and constructs or destroys its line styles.
// FUNCTION: 0x00947970
void GFxArrayData::FUN_00947970(unsigned n) {
    unsigned old = size;
    size = n;
    if (n < old) {
        for (unsigned i = n; i < old; ++i)
            data[i].~GFxLineStyle();
    }
    unsigned raw = capacity;
    unsigned cap = raw & 0x3fffffff;
    // Widen the zero test so VC8 preserves the common construction path.
    if (((unsigned __int64)n << 32) == 0) {
        ClearAllocation();
    } else if (size > cap || size <= (cap >> 1)) {
        FUN_00946FD0(size + (size >> 2));
    }
    if (old < n) {
        for (unsigned i = old; i < n; ++i) {
            GFxLineStyle* p = data + i;
            if (p) new (p, LineStylePlacement()) GFxLineStyle;
        }
    }
}



