#include "CCArea.h"

// out of line in the exe (0x0086BEE0)
template<> bool std::vector<void*>::empty() const;

// Core::MapEraseDeleteVector<int,?> 0x00680DE0: erases the key's entry and deletes its vector; the map in ecx, the key
// by address. No header declares it yet.
struct Core {
    template<class K, class V> void MapEraseDeleteVector(const K& key);
};

// FUNCTION: 0x00687A50
void CCArea::RemoveObjectFromTeam(CGameObject* object, int team)
{
    if (team != -1) {
        int type = object->objectType;
        TeamMap* map = GetTeamMapForType(type);
        ECBase::ECDynArray<void*>* members = map->FindValue(team);
        if (members != 0) {
            void* id = (void*)object->CGameObject_data.Get();
            members->RemoveValue(id);
            if (members->empty()) {
                ((Core*)map)->MapEraseDeleteVector<int, ECBase::ECDynArray<void*>*>(team);
            }
        }
    }
}
