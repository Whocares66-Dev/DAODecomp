#include "Animation/AnimationManager.h"

// FUNCTION: 0x0080E2F0
void Animation::AnimationManager::DeleteEventList() throw()
{
    Core::ListQueue<void*>* queue = reinterpret_cast<Core::ListQueue<void*>*>(this);
    for (Core::ListQueue<void*>::iterator it = queue->begin(); it != queue->end(); ++it) {
        void* p = *it;
        if (p) ::operator delete(p);
    }
    queue->clear();
}
