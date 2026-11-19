// Candidate for 0x005D0E00 EC::ChunkManager::GetRoomName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EC {
struct RoomBounds;
}

namespace Core {
class Map {
public:
    template <class K, class V>
    void* MapFindValue(K* key);
};
}

namespace EC {
class ChunkManager {
public:
    int pad0[0x45c / 4];
    Core::Map IAreaLayout_data;
    void* GetRoomName(int roomId);
};
}

// FUNCTION: 0x005D0E00
void* EC::ChunkManager::GetRoomName(int roomId)
{
    void* p = IAreaLayout_data.MapFindValue<int, RoomBounds>(&roomId);
    return (char*)p + 0x18;
}
