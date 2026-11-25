#include <intrin.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
#include <vector>
template<> bool std::vector<void*>::empty() const;
template<class K, class V> struct Map {
    V* FindValue(const K& key);
};
class VectorOps {
public:
    template<class T> void VectorRemoveValue(const T& value);
    template<class K, class V> void MapEraseDeleteVector(const K& key);
};
typedef Map<int, std::vector<void*>*> TeamMap;
struct ObjectTypeArgument { int value; };
class CCArea {
public:
    TeamMap* GetTeamMapForType(ObjectTypeArgument object_type);
    void RemoveObjectFromTeam(CGameObject* object, int team);
};
// FUNCTION: 0x00687A50
void CCArea::RemoveObjectFromTeam(CGameObject* object, int team)
{
    if (team != -1) {
        ObjectTypeArgument type = {object->objectType};
        TeamMap* map = GetTeamMapForType(type);
        _ReadWriteBarrier();
        std::vector<void*>* vec = *map->FindValue(team);
        if (vec != 0) {
            void* p = (void*)object->CGameObject_data.Get();
            ((VectorOps*)vec)->VectorRemoveValue<void*>(p);
            if (vec->empty()) {
                ((VectorOps*)map)->MapEraseDeleteVector<int, std::vector<void*>*>(team);
            }
        }
    }
}
