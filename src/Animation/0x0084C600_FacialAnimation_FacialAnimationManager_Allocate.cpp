// Candidate for 0x0084C600 FacialAnimation::FacialAnimationManager::Allocate.

void * __cdecl operator_new(unsigned int size);

namespace FacialAnimation {
class FacialAnimationManager {
public:
    static unsigned int s_allocatedBytes;
    static void * __cdecl Allocate(unsigned int size);
};
}

unsigned int FacialAnimation::FacialAnimationManager::s_allocatedBytes;

// FUNCTION: 0x0084C600
void * __cdecl FacialAnimation::FacialAnimationManager::Allocate(unsigned int size)
{
    void *p = operator_new(size);
    if (p != 0) {
        s_allocatedBytes = s_allocatedBytes + size;
    }
    return p;
}
