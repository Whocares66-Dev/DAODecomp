#include "Animation/AnimationManager.h"

// FUNCTION: 0x0080E2F0
template<> void Core::ListQueue<void*>::DeleteAll() throw()
{
    for (iterator it = begin(); it != end(); ++it) {
        void* p = *it;
        if (p) ::operator delete(p);
    }
    clear();
}
