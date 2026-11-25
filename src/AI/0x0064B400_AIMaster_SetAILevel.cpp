#include "CCObject.h"
#include "SmartData/Attribute.h"
#include "AIMaster/LevelList.h"  // verified class header (tools/adopt.py)



namespace AIImplementation {
class AIMaster {
public:
    class LevelList {
    public:
        int AddUnique(unsigned int objectId);
        int unk0[5];
    };

    int ClearAILevel(void* object);
    int SetAILevel(CCObject* object, unsigned int level);
    ::AIMaster::LevelList levelLists[5];
};

__forceinline int SetAILevelImpl(AIMaster* self, CCObject* object, unsigned int level)
{
    if (level > 4 || object == 0) return 0;
    CCObject* obj = object;
    if (obj->aiLevel != -1) self->ClearAILevel(obj);
    int r = ((int)level == -1) ? 1 : self->levelLists[level].AddUnique(obj->CGameObject_data.Get());
    if (r) obj->SetAILevel(level);
    return r;
}

// FUNCTION: 0x0064B400
int AIMaster::SetAILevel(CCObject* object, unsigned int level)
{ return SetAILevelImpl(this, object, level); }

} // namespace AIImplementation
