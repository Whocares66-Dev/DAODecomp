#include "CCArea.h"

// FUNCTION: 0x00687980
void CCArea::AddObjectToTeam(CGameObject* object, int team)
{
    if (team != -1) {
        int type = object->objectType;
        TeamMap* map = GetTeamMapForType(type);
        ECBase::ECDynArray<void*>* list = map->FindValue(team);
        if (list == 0) {
            list = new ECBase::ECDynArray<void*>(0);
            map->entries.insert(std::pair<const int, ECBase::ECDynArray<void*>*>(team, list));
        }
        void* id = (void*)object->CGameObject_data.Get();
        list->push_back(id);
    }
}
