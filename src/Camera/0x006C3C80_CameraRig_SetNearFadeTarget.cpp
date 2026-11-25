#include <map>
#include "Map.h"
#include <xtree>





class CameraRig {
public:
    char pad0[0xA8];
    Map<unsigned int, float> nearFadeTargets;
    void SetNearFadeTarget(float target, unsigned int objectId);
};

// FUNCTION: 0x006C3C80
void CameraRig::SetNearFadeTarget(float target, unsigned int objectId)
{
    if (objectId != ~0u) {
        nearFadeTargets.entries[objectId] = target;
        return;
    }
    Map<unsigned int, float>::Iterator i;
    for (nearFadeTargets.Begin(i); i.valid; nearFadeTargets.Next(i)) {
        objectId = nearFadeTargets.Key(i);
        nearFadeTargets.entries[objectId] = target;
    }
}
