// Candidate for 0x005B6530 SoundEventInstance::ApplyEventProperties.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
struct EventProperties {
    char pad0[0x14];
    int field14;
    char pad1[0x08];
    float field20;
};

class SoundEventInstance {
public:
    char pad0[0x10];
    float maxDistance;
    char pad1[0x4];
    int is3D;
    char pad2[0x70 - 0x1C];
    EclipsePrivate::CContent* content;
    EventProperties* cachedProperties;
    bool ApplyEventProperties();
};

// FUNCTION: 0x005B6530
bool SoundEventInstance::ApplyEventProperties()
{
    EclipsePrivate::CContent* c = content;
    if (c != 0) {
        EventProperties* p = cachedProperties;
        if (p != 0) {
            is3D = p->field14;
            maxDistance = p->field20;
            // The header leaves this slot's signature unspecified.
            typedef bool (__thiscall *SetPropertiesFn)(EclipsePrivate::CContent*, void*);
            return reinterpret_cast<SetPropertiesFn>(
                (*reinterpret_cast<void***>(c))[37])(c, p);
        }
    }
    return false;
}
