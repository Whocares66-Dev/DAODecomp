#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"

namespace std { template<> void vector<void*>::push_back(void* const& value); }

namespace EC {
class ChunkManager {
public:
    int pad0[0x4b0 / 4];
    Multithreading::Mutex mutex4B0;
    ECBase::ECDynArray<void*> pendingRooms;
    void AddPendingRoom(void* room);
};
}

// FUNCTION: 0x005C9A50
void __thiscall EC::ChunkManager::AddPendingRoom(void* room)
{
    mutex4B0.Lock(-1);
    room = *(void**)((int)room + 0x14);
    if (pendingRooms.IndexOf(room) == -1)
        pendingRooms.push_back(room);
    mutex4B0.Unlock();
}
