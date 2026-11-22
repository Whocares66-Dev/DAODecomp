// Candidate for 0x005D0D40 EC::ChunkManager::GetRoomBoundsMax.

#include "EC/RoomBounds.h"

class Vector3 {
public:
    void* CopyXYZ(void* src);
};

namespace Core {
struct MapHolder {
    EC::RoomBounds* MapFindValue(int* key);
};
}

namespace EC {
class ChunkManager {
public:
    char pad0[0x45c];
    Core::MapHolder roomBounds45c;
    void* GetRoomBoundsMax(void* outVec3, int roomId);
};
}

// The recovered header uses the SDK typedef's name for its storage declaration.
#define wstring sdk_wstring
#include <xstring>
#undef wstring

template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string(const std::sdk_wstring&);
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();

// FUNCTION: 0x005D0D40
void* EC::ChunkManager::GetRoomBoundsMax(void* outVec3, int roomId)
{
    const EC::RoomBounds& rb = *roomBounds45c.MapFindValue(&roomId);
    float bounds[6] = { rb.minX, rb.minY, rb.minZ, rb.maxX, rb.maxY, rb.maxZ };
    std::sdk_wstring name(reinterpret_cast<const std::sdk_wstring&>(rb.name));
    ((Vector3*)outVec3)->CopyXYZ(&bounds[3]);
    return outVec3;
}

