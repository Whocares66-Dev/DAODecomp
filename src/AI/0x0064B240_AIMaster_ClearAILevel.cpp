// Candidate for 0x0064B240 AIMaster::ClearAILevel. Check: python tools/daocheck.py <this file>

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class AIMaster;

class AIObjectStandIn {
public:
    char pad0[4];
    SmartData::Attribute attr;
    char pad1[0x2b0 - 4 - sizeof(SmartData::Attribute)];
    unsigned int level;
};

class AIMaster {
public:
    class LevelList {
    public:
        int Remove(unsigned int objectId);
        int unk0[5];
    };
    int ClearAILevel(void* object);
    LevelList levelLists[5];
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
