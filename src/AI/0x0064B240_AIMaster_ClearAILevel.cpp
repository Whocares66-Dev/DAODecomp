#include "SmartData/Attribute.h"
// Candidate for 0x0064B240 AIMaster::ClearAILevel. Check: python tools/daocheck.py <this file>

#include "AIMaster/LevelList.h"  // verified class header (tools/adopt.py)


class AIObjectStandIn {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
    char pad1[0x2b0 - 4 - sizeof(SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>)];
    unsigned int level;
};

namespace {
class AIMaster {
public:
    int ClearAILevel(void* object);
    ::AIMaster::LevelList levelLists[5];
};

// FUNCTION: 0x0064B240
int AIMaster::ClearAILevel(void* object)
{
    AIObjectStandIn* obj = (AIObjectStandIn*)object;
    unsigned int level = obj->level;
    if (level <= 4) {
        unsigned int objectId = obj->attr.Get();
        int r = levelLists[level].Remove(objectId);
        if (r == 1) {
            typedef void (__thiscall *VFn)(void*, int);
            int* vt = *(int**)object;
            VFn fn = (VFn)vt[0x150 / 4];
            fn(object, -1);
        }
        return r;
    }
    return 0;
}

} // namespace
