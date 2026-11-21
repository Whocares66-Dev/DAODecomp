#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace SmartData {
class Attribute {
public:
    int pad0[4];
    void* Get();
};
}
namespace std {
template<class T> struct vector {
    bool empty();
};
}
template<class K, class V> struct Map {
    V* FindValue(const K& key);
};
class Core {
public:
    template<class T> void VectorRemoveValue(const T& value);
    template<class K, class V> void MapEraseDeleteVector(const K& key);
};
typedef Map<int, std::vector<void*>*> TeamMap;
class CGameObject {
public:
    int pad0;
    SmartData::Attribute attr;
    unsigned char objectType;
};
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
            void* p = object->attr.Get();
            ((Core*)vec)->VectorRemoveValue<void*>(p);
            if (vec->empty()) {
                ((Core*)map)->MapEraseDeleteVector<int, std::vector<void*>*>(team);
            }
        }
    }
}
