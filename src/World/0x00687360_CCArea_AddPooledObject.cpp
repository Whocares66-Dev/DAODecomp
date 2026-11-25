#include "CCArea.h"

// out of line in the exe (stdext::hash_map<std::wstring,?>::count 0x005066E0; its caller tests the result's low byte)
template<> CCArea::CreaturePoolMap::Map::size_type CCArea::CreaturePoolMap::Map::_Mybase::count(const ECBase::ECString& key) const;

// inline helpers: the new pool's pointer passes by value through the insertion (the exe keeps it in a reused
// argument slot)
static __forceinline ECBase::ECDynArray<unsigned int>* NewPool() { return new ECBase::ECDynArray<unsigned int>(0); }
static __forceinline void InsertPool(CCArea::CreaturePoolMap& pools, const ECBase::ECString& key, ECBase::ECDynArray<unsigned int>* ids) { pools.Insert(key, ids); }

// FUNCTION: 0x00687360
void CCArea::AddPooledObject(const ECBase::ECString& templateName, unsigned int id)
{
    if (!templateName.empty()) {
        if (!(unsigned char)creaturePools.map.count(templateName)) {
            InsertPool(creaturePools, templateName, NewPool());
        }
        ECBase::ECDynArray<unsigned int>* ids = *creaturePools.FindOrDefault(templateName);
        if (ids != 0)
            ids->FindOrAppend(id);
    }
}
