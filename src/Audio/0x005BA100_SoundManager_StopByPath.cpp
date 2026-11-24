#include "SoundManager.h"
#include "SoundEventInstance.h"

#pragma strict_gs_check(on)
// FUNCTION: 0x005BA100
void SoundManager::StopByPath(ECBase::ECString* path)
{
    unsigned int count = liveInstances.size();
    for (unsigned int i = 0; i < count; ++i) {
        ECBase::ECString name;
        (*liveInstances.GetOrDefault(i))->GetEventPath(&name);
        if (name == *path) {
            (*liveInstances.GetOrDefault(i))->Stop(false);
        }
    }
}
