#include "TexManager/PendingLoads.h"

typedef TexManager::PendingLoads::Map PendingLoadMap;
template<> void std::list<PendingLoadMap::value_type>::clear();
template<> void std::vector<PendingLoadMap::_Myvec_value_type>::_Assign_n(size_type, const PendingLoadMap::_Myvec_value_type&);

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
