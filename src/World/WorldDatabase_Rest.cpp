#include "WorldDatabase.h"
#include "EC/GameObjectProxy.h"
#include "Stub.h"

WorldDatabase *g_worldDatabase;
void FUN_005BDCF0(); // Folded no-op.

typedef stdext::_Hmap_traits<unsigned int, EC::WDObject *, ECBase::ECHashParams<unsigned int>,
                             std::allocator<std::pair<const unsigned int, EC::WDObject *> >, false>
    WorldObjectHashTraits;
typedef stdext::_Hash<WorldObjectHashTraits> WorldObjectHash;

// Keep the executable's out-of-line STL calls and inline the vector append.
template <> void WorldObjectHash::clear();
template <> WorldObjectHash::size_type WorldObjectHash::erase(const key_type &key);
template <> std::pair<WorldObjectHash::iterator, bool> WorldObjectHash::insert(const value_type &value);
template <>
std::vector<unsigned int>::iterator std::vector<unsigned int>::insert(iterator where, const unsigned int &value);
template __forceinline void std::vector<unsigned int>::push_back(const unsigned int &value);

// FUNCTION: 0x004C52E0
WorldDatabase *WorldDatabase::CreateInstance()
{
    FUN_005BDCF0();
    return g_worldDatabase = new WorldDatabase();
}

// From src/World/0x004C5360_WorldDatabase_DestroyInstance.cpp
// FUNCTION: 0x004C5360
void WorldDatabase::DestroyInstance()
{
    if (g_worldDatabase != 0)
    {
        g_worldDatabase->Reset(false);
        g_worldDatabase = 0;
    }
}

// From src/World/0x004C5380_WorldDatabase_Get.cpp
// FUNCTION: 0x004C5380
WorldDatabase *WorldDatabase::Get()
{
    return g_worldDatabase;
}
