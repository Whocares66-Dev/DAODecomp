// Candidate for 0x005D0D40 EC::ChunkManager::GetRoomBoundsMax.

namespace std {
struct wstring {
    int pad[3];
    wchar_t buf[8];
    wstring(const wstring& other);
    ~wstring();
};
}

class Vector3 {
public:
    float v[3];
    Vector3(const Vector3& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; }
    void* CopyXYZ(void* src);
};

namespace Core {
struct MapHolder {
    void* MapFindValue(int* key);
};
}

namespace EC {
struct RoomBounds {
    Vector3 mins;
    Vector3 maxs;
    std::wstring name;
};

class ChunkManager {
public:
    char pad0[0x45c];
    Core::MapHolder roomBounds45c;
    void* GetRoomBoundsMax(void* outVec3, int roomId);
};
}

// FUNCTION: 0x005D0D40
void* EC::ChunkManager::GetRoomBoundsMax(void* outVec3, int roomId)
{
    EC::RoomBounds rb = *(EC::RoomBounds*)this->roomBounds45c.MapFindValue(&roomId);
    ((Vector3*)outVec3)->CopyXYZ(&rb.maxs);
    return outVec3;
}
