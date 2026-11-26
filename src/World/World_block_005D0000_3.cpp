#include "EC/RoomBounds.h"
#include "Math/Vector3.h"
#include <xstring>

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

template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string(const std::wstring&);
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();

extern float DAT_00AFFFAC;   // 0x3f333333 (0.7f)
extern float DAT_00B58750;   // 0.7f

class CClientExoApp {
public:
    int GetGameMode();
};
extern CClientExoApp* g_clientExoApp;

namespace Math {
struct SineFade {
    float start;      // +0x00
    float target;     // +0x04
    float duration;   // +0x08
    float current;    // +0x0C
    float unk10;      // +0x10
    float elapsed;    // +0x14
    float unk18;      // +0x18
    bool active;      // +0x1C
    char pad[3];
};
}

class CRoom {
public:
    virtual ~CRoom() {}
    void StartDarknessFade(int seen, bool immediate);
    char pad0[0x324];               // +0x04 .. +0x327
    Math::SineFade darknessFade;    // +0x328
    int pad1[(0x364 - 0x348) / 4];  // +0x348 .. +0x363
    float darknessLevel;            // +0x364
};

class IRoomLayout {
public:
    bool IsLoadPending();
    int pad0[0x264 / 4];   // +0x00 .. +0x263
    int loadState;         // +0x264
};

// From src/World/0x005D0D40_EC_ChunkManager_GetRoomBoundsMax.cpp
// FUNCTION: 0x005D0D40
void* EC::ChunkManager::GetRoomBoundsMax(void* outVec3, int roomId)
{
    const EC::RoomBounds& rb = *roomBounds45c.MapFindValue(&roomId);
    float bounds[6] = { rb.minX, rb.minY, rb.minZ, rb.maxX, rb.maxY, rb.maxZ };
    std::wstring name(reinterpret_cast<const std::wstring&>(rb.name));
    ((Vector3*)outVec3)->CopyXYZ(&bounds[3]);
    return outVec3;
}

// From src/World/0x005D2150_CRoom_StartDarknessFade.cpp
// FUNCTION: 0x005D2150
void CRoom::StartDarknessFade(int seen, bool immediate)
{
    float fVar1 = darknessFade.current;
    float local_8 = 0.0f;
    switch (seen) {
    case 0: local_8 = 1.0f; break;
    case 2: local_8 = DAT_00B58750; break;
    }
    float dur = DAT_00AFFFAC;
    if (immediate ||
        (g_clientExoApp != 0 && g_clientExoApp->GetGameMode() == 9)) {
        dur = 0.0f;
    }
    darknessFade.start = fVar1;
    darknessFade.target = local_8;
    darknessFade.duration = dur;
    darknessFade.elapsed = 0.0f;
    if (dur > 0.0f) {
        darknessFade.current = fVar1;
        darknessFade.active = true;
    } else {
        darknessFade.current = local_8;
        darknessFade.active = false;
    }
    darknessLevel = darknessFade.current;
}

// From src/World/0x005D33C0_IRoomLayout_IsLoadPending.cpp
// FUNCTION: 0x005D33C0
bool IRoomLayout::IsLoadPending()
{
    return loadState == 0;
}
