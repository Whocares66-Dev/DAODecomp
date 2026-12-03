#include "FacialAnimation/FacialAnimationManager.h"
#include "Multithreading/ScopedLock.h"

// Unloads every blueprint name that maps to the given blueprint; false when the
// blueprint is null, none maps to it, or one fails to unload.
// FUNCTION: 0x0084CC50
bool FacialAnimation::FacialAnimationManager::UnloadBlueprintsOf(void *blueprint)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    if (blueprint == 0)
        return false;
    bool found = false;
    StringMap<FacialAnimationBlueprint *, ECBase::ECString>::Cursor it = blueprints.First();
    while (it.second)
    {
        if (blueprints.GetValue(it) == blueprint)
        {
            if (!UnloadBlueprint(const_cast<ECBase::ECString *>(&it.first->first)))
                return false;
            found = true;
        }
        blueprints.Next(it);
    }
    if (!found)
        return false;
    return true;
}
