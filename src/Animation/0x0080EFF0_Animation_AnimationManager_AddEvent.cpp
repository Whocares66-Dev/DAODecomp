#include "Animation/AnimationManager.h"
#include "Multithreading/ScopedLock.h"

// FUNCTION: 0x0080EFF0
void Animation::AnimationManager::AddEvent(void* event, unsigned char targets)
{
    if (event != 0) {
        Multithreading::ScopedLock lock(&mutexE0, true);
        if ((targets & 1) != 0) {
            listA0.push_back(event);
        }
        if ((targets & 2) != 0) {
            listB0.push_back(event);
        }
    }
}
