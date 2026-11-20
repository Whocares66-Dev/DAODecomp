#include <stdlib.h>

typedef void* (__cdecl *AllocFn)(unsigned, const char*, int);
typedef void (__cdecl *FreeFn)(void*, int);
void FUN_0041CDD0();
void FUN_0041CDE0(void*, int);
namespace Fesl {
struct AllocatorImpl {
    virtual void v0();
    AllocFn alloc;
    FreeFn free;
    AllocatorImpl() {}
};
struct Allocator { static void Init(AllocFn, FreeFn); };
}
extern Fesl::AllocatorImpl* DAT_00C1D9E0;
// FUNCTION: 0x00426A10
void Fesl::Allocator::Init(AllocFn alloc, FreeFn freeFn)
{
    if (!DAT_00C1D9E0) {
        AllocatorImpl* p;
        if (alloc) {
            p = (AllocatorImpl*)alloc(12, "AllocatorImpl::Init", 0);
            if (p) {
                p->alloc = alloc;
                p->free = freeFn;
                p->AllocatorImpl::AllocatorImpl();
                DAT_00C1D9E0 = p;
                return;
            }
        } else {
            p = (AllocatorImpl*)malloc(12);
            if (p) {
                p->alloc = (AllocFn)FUN_0041CDD0;
                p->free = FUN_0041CDE0;
                p->AllocatorImpl::AllocatorImpl();
                DAT_00C1D9E0 = p;
                return;
            }
        }
        DAT_00C1D9E0 = 0;
    }
}

