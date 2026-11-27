// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Allocator.h"
#include <new>
#include <stdlib.h>

void* __cdecl FUN_0041CDD0(unsigned, const char*, int);
void __cdecl FUN_0041CDE0(void*, int);
extern Fesl::Allocator* DAT_00C1D9E0;

// FUNCTION: 0x00426A10
void Fesl::Allocator::Init(AllocFn alloc, FreeFn freeFn)
{
    if (!DAT_00C1D9E0) {
        Allocator* p;
        if (alloc) {
            p = static_cast<Allocator*>(alloc(sizeof(Allocator), "AllocatorImpl::Init", 0));
            if (p) {
                p->pAllocFn = alloc;
                p->pFreeFn = freeFn;
                ::new (p) Allocator;
                DAT_00C1D9E0 = p;
                return;
            }
        } else {
            p = static_cast<Allocator*>(malloc(sizeof(Allocator)));
            if (p) {
                p->pAllocFn = FUN_0041CDD0;
                p->pFreeFn = FUN_0041CDE0;
                ::new (p) Allocator;
                DAT_00C1D9E0 = p;
                return;
            }
        }
        DAT_00C1D9E0 = 0;
    }
}

// FUNCTION: 0x0042C040
void FUN_0042C040(Fesl::Allocator::AllocFn allocFn, Fesl::Allocator::FreeFn freeFn) {
    Fesl::Allocator::Init(allocFn, freeFn);
}
