// Candidate for 0x0084C630 FacialAnimation::FacialAnimationManager::Free. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECMemory {
void __cdecl operator_delete(void *p);
}

namespace FacialAnimation {
class FacialAnimationManager {
public:
    static unsigned int s_allocatedBytes;
    static void __cdecl Free(void *p, unsigned int size);
};
}

unsigned int FacialAnimation::FacialAnimationManager::s_allocatedBytes;

// FUNCTION: 0x0084C630
void __cdecl FacialAnimation::FacialAnimationManager::Free(void *p, unsigned int size)
{
    ECMemory::operator_delete(p);
    s_allocatedBytes = s_allocatedBytes - size;
}
