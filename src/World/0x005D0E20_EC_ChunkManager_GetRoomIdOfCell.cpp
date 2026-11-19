// Candidate for 0x005D0E20 EC::ChunkManager::GetRoomIdOfCell. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Core {
public:
    template<class K, class V> V* MapFindValue(K* key);
};

namespace EC {
class ChunkManager {
public:
    int pad0[0x448 / 4];
    Core IAreaLayout_data;
    int GetRoomIdOfCell(int key);
};
}

// FUNCTION: 0x005D0E20
int EC::ChunkManager::GetRoomIdOfCell(int key)
{
    int* piVar1 = IAreaLayout_data.MapFindValue<int, int>(&key);
    return *piVar1;
}
