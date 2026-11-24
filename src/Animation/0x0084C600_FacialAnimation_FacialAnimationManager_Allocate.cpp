// Candidate for 0x0084C600 FacialAnimation::FacialAnimationManager::Allocate.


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
    void *p = ::operator new(size);
    if (p != 0) {
        s_allocatedBytes = s_allocatedBytes + size;
    }
    return p;
}
