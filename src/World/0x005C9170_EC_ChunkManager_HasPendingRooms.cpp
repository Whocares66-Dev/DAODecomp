namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
};
}

namespace std {
template<class T>
struct vector {
    bool empty() const;
};
}

namespace EC {
class ChunkManager {
public:
    bool HasPendingRooms();
    char pad0[0x4b0];
    Multithreading::Mutex roomMutex;
    char pad1[0x1f];
    std::vector<void*> pendingRooms;
};
}

// FUNCTION: 0x005C9170
bool EC::ChunkManager::HasPendingRooms()
{
    roomMutex.Lock(-1);
    bool result = !pendingRooms.empty();
    roomMutex.Unlock();
    return result;
}
