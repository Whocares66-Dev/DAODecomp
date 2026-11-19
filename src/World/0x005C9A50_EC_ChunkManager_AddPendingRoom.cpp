namespace Multithreading {
class Mutex {
public:
    int unk[8];
    bool Lock(int timeout);
    bool Unlock();
};
}

namespace Core {
class Vector {
public:
    int VectorIndexOf(void** value);
};
}

namespace std {
template<class T>
struct vector {
    void push_back(const T& v);
};
}

namespace EC {
class ChunkManager {
public:
    int pad0[0x4b0 / 4];
    Multithreading::Mutex mutex4B0;
    std::vector<void*> pendingRooms;
    void AddPendingRoom(void* room);
};
}

// FUNCTION: 0x005C9A50
void __thiscall EC::ChunkManager::AddPendingRoom(void* room)
{
    mutex4B0.Lock(-1);
    room = *(void**)((int)room + 0x14);
    if (reinterpret_cast<Core::Vector*>(&pendingRooms)->VectorIndexOf(&room) == -1)
        pendingRooms.push_back(room);
    mutex4B0.Unlock();
}
