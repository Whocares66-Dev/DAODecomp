#include "Animation/AnimationManager.h"
#include "Multithreading/ScopedLock.h"

// FUNCTION: 0x0080E3A0
void Animation::AnimationManager::ClearEvents(unsigned char which)
{
    Multithreading::ScopedLock lock(&mutexE0, true);
    Core::ListQueue<void*>* p = &listA0;
    if ((which & 1) == 0) {
        p = &listB0;
    }
    if (p->size() != 0) {
        reinterpret_cast<AnimationManager*>(p)->DeleteEventList();
    }
}
