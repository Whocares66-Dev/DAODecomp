#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
// Candidate for 0x005D0C80 EC::ChunkManager::GetRoomBoundsMin.



namespace Core {
struct MapHolder {
    void* MapFindValue(int* key);
};
}

class Vector3 {
public:
    void* CopyXYZ(void* src);
};

namespace EC {
class IAreaLayout {
public:
    virtual ~IAreaLayout();
};

class ChunkManager : public IAreaLayout {
public:
    char pad0[0x45c - 0x4];
    Core::MapHolder roomBounds45c;
    char pad1[0x4B0 - 0x460];
    int pad2;
    virtual ~ChunkManager();
    void* GetRoomBoundsMin(void* outVec3, int roomId);
};
}

// FUNCTION: 0x005D0C80
void* EC::ChunkManager::GetRoomBoundsMin(void* outVec3, int roomId)
{
    void* out = outVec3;
    float* p = (float*)roomBounds45c.MapFindValue(&roomId);
    struct Buf { float f[6]; };
    Buf v;
    v.f[0] = p[0];
    v.f[1] = p[1];
    v.f[2] = p[2];
    v.f[3] = p[3];
    v.f[4] = p[4];
    v.f[5] = p[5];
    std::wstring name(*(std::wstring*)(p + 6));
    ((Vector3*)out)->CopyXYZ(&v);
    return out;
}
