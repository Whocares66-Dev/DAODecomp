#include "CCArea.h"
#include "CClientExoApp.h"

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
