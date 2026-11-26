#include "TexManager/PendingLoads.h"

template<> StringMap<TexManager::TextureLoadTask*, ECBase::ECString>::StringMap(TexManager::TextureLoadTask* defaultValue);

typedef TexManager::PendingLoads::Map PendingLoadMap;

template<> void std::list<PendingLoadMap::value_type>::clear();

template<> void std::vector<PendingLoadMap::_Myvec_value_type>::_Assign_n(size_type, const PendingLoadMap::_Myvec_value_type&);


// From src/Rendering/0x0084AA60_TexManager_PendingLoads_PendingLoads.cpp
// FUNCTION: 0x0084AA60
TexManager::PendingLoads::PendingLoads() : StringMap<TextureLoadTask*, ECBase::ECString>(0), pool(0x400)
{
}

// From src/Rendering/0x0084AAC0_TexManager_PendingLoads_PendingLoads.cpp
// FUNCTION: 0x0084AAC0
TexManager::PendingLoads::~PendingLoads()
{
    Cursor cursor = First();
    while (cursor.second) {
        TextureLoadTask* task = GetValue(cursor);
        pool.Free((void**)&task);
        Next(cursor);
    }
    map.clear();
}
