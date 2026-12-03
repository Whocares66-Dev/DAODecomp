#include "FacialAnimation/FacialAnimationManager.h"
#include "Multithreading/ScopedLock.h"

// Unloads every blueprint name that maps to the given blueprint; false when the
// blueprint is null, none maps to it, or one fails to unload.
// NONMATCHING: 136 bytes differ; register colouring: this in ebx and the blueprint list in edi (exe: this in edi, the list in ebp, end node in ebx)
// FUNCTION: 0x0084CC50
bool FacialAnimation::FacialAnimationManager::UnloadBlueprintsOf(void *blueprint)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    if (blueprint == 0)
        return false;
    bool found = false;
    if (!blueprints.map.empty())
    {
        StringMap<FacialAnimationBlueprint *, ECBase::ECString>::Map::const_iterator it = blueprints.map.begin();
        do
        {
            if (it->second == blueprint)
            {
                if (!UnloadBlueprint(const_cast<ECBase::ECString *>(&it->first)))
                    return false;
                found = true;
            }
            ++it;
        } while (it != blueprints.map.end());
    }
    if (!found)
        return false;
    return true;
}
