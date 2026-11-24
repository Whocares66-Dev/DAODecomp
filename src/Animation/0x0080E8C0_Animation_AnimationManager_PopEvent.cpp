#include "Animation/AnimationManager.h"
#include "Multithreading/ScopedLock.h"

// FUNCTION: 0x0080E8C0
void* Animation::AnimationManager::PopEvent(unsigned char which)
{
    Multithreading::ScopedLock lock(&mutexE0, true);
    void* result = 0;
    Core::ListQueue<void*>* p = &listA0;
    if ((which & 1) == 0) {
        p = &listB0;
    }
    if (p->size() != 0) {
        result = p->PopFront();
    }
    return result;
}
