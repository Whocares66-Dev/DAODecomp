#include "gfx/GAtomic.h"

#pragma inline_depth(0)
void ForceEmit_GLock_Locker_Dtor(GLock* lock)
{
    GLock::Locker locker(lock);
}
#pragma inline_depth()

// FUNCTION: 0x00416D60 GLock::Locker::~Locker
