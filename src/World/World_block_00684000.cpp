#include "CCArea.h"
#include "CClientExoApp.h"

// out of line in the exe: std::vector<unsigned int>::size 0x0067D390, std::vector<?*>::push_back 0x006F1340
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template<> void std::vector<void*>::push_back(void* const& value);

// the found iterator copied member by member out of TryFind's returned temporary (the exe reads its words through the
// returned pointer and the flag as a byte)
static __forceinline void CopyIterator(CCArea::DoorMap::Iterator& to, const CCArea::DoorMap::Iterator& from)
{
    to.it = from.it;
    to.valid = from.valid;
}

// out of line in the exe: stdext::hash_map<std::wstring,?>::count 0x005066E0 (its caller tests the result's low byte),
// std::vector<unsigned int>::size 0x0067D390
template<> CCArea::CreaturePoolMap::Map::size_type CCArea::CreaturePoolMap::Map::_Mybase::count(const ECBase::ECString& key) const;
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

// the new pool, every slot -1, inserted under its key (inline in the exe; the pointer passes by value)
static __forceinline void PutPool(CCArea::CreaturePoolMap& pools, const ECBase::ECString& key,
                                  ECBase::ECDynArray<unsigned int>* value)
{
    ECBase::ECDynArray<unsigned int>* pool = value;
    for (unsigned int i = 0; i < pool->size(); ++i)
        (*pool)[i] = 0xffffffffu;
    pools.Insert(key, value);
}

// out of line in the exe (0x0086BEE0)
template<> bool std::vector<void*>::empty() const;

// Core::MapEraseDeleteVector<int,?> 0x00680DE0: erases the key's entry and deletes its vector; the map in ecx, the key
// by address. No header declares it yet.
struct Core {
    template<class K, class V> void MapEraseDeleteVector(const K& key);
};

// From src/World/0x00685100_CCArea_GetDoorsBetweenRooms.cpp
// FUNCTION: 0x00685100
void CCArea::GetDoorsBetweenRooms(unsigned int roomA, unsigned int roomB, std::vector<void*>* outDoors)
{
    unsigned int lo;
    unsigned int hi;
    if (roomA <= roomB) {
        lo = roomA;
        hi = roomB;
    } else {
        lo = roomB;
        hi = roomA;
    }
    std::pair<unsigned int, unsigned int> key(lo, hi);
    DoorMap::Iterator found;
    CopyIterator(found, doorsBetweenRooms.TryFind(key));
    if (!found.valid) {
        return;
    }
    ECBase::ECDynArray<unsigned int>* doors = doorsBetweenRooms.ValuePtr(found);
    for (unsigned int idx = 0; idx < doors->size(); ++idx) {
        void* door = g_clientExoApp->GetPlaceableById((*doors)[idx]);
        if (door != 0) {
            outDoors->push_back(door);
        }
    }
}

// From src/World/0x00687410_CCArea_CreatePool.cpp
// FUNCTION: 0x00687410
bool CCArea::CreatePool(ResRef* name, unsigned int size)
{
    if (g_clientExoApp->GetGameMode() == 9 && size != 0 && size <= 50) {
        ECBase::ECString key;
        name->ToString(&key);
        CreaturePoolMap& pools = creaturePools;
        if (static_cast<unsigned char>(pools.map.count(key)) == 0) {
            ECBase::ECDynArray<unsigned int>* pool = new ECBase::ECDynArray<unsigned int>(size);
            PutPool(pools, key, pool);
            return true;
        }
    }
    return false;
}

// From src/World/0x00687A50_CCArea_RemoveObjectFromTeam.cpp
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
