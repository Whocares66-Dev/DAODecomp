#include "TexManager/PendingLoads.h"

namespace Multithreading {
    void Yield();
}

template<> void std::list<TexManager::PendingLoads::Map::value_type>::clear();
template<> void std::vector<TexManager::PendingLoads::Map::_Myvec_value_type>::_Assign_n(size_type, const TexManager::PendingLoads::Map::_Myvec_value_type&);

// FUNCTION: 0x0084ABB0
void TexManager::PendingLoads::WaitAndClear()
{
    Cursor cursor = First();
    while (cursor.second) {
        TextureLoadTask* task = GetValue(cursor);
        TextureLoadTask* __restrict rt = task;
        void* p = task;
        if (!rt->done) {
            do {
                Multithreading::Yield();
            } while (!task->done);
        }
        pool.Free(&p);
        Next(cursor);
    }
    map.clear();
}
