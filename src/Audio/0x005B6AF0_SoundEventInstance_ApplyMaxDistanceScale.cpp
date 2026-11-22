#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)

class SoundEventInstance {
public:
    char pad0[0x10];
    float maxDistance;
    char pad1[0x34 - 0x14];
    float distanceScale;
    char pad2[0x70 - 0x38];
    EclipsePrivate::CContent* content;
    bool ApplyMaxDistanceScale();
};

// FUNCTION: 0x005B6AF0
bool SoundEventInstance::ApplyMaxDistanceScale()
{
    if (content != 0) {
        if (content->SetCustomRolloffMaxDistance(distanceScale * maxDistance))
            return true;
    }
    return false;
}
