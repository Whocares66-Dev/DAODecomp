// Candidate for 0x0084C620 FacialAnimation::FacialAnimationManager::AllocateDebug. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <intrin.h>
namespace FacialAnimation {
class FacialAnimationManager {
public:
    static void * __cdecl Allocate(unsigned int size);
    static void * __cdecl AllocateDebug(unsigned int size);
};
}

// FUNCTION: 0x0084C620
void * __cdecl FacialAnimation::FacialAnimationManager::AllocateDebug(unsigned int size)
{
    void *p = Allocate(size);
    _ReadWriteBarrier();
    return p;
}
