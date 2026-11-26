#include <string>
#include "Math/Vector3.h"
#include "Multithreading/ThreadManager.h"
#include "FreeLODMemoryTask.h"  // verified class header (tools/adopt.py)

template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();



namespace Core {
struct MapHolder {
    void* MapFindValue(int* key);
};
}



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

extern float DAT_00AE2E00;   // -1.0f

class CRoom {
public:
    virtual ~CRoom() {}
    void SetFadeEnabled(bool lit);
    int pad0[0x2F0 / 4];      // +0x04 .. +0x2F3 (vftable pointer at +0 is implicit)
    bool fadeEnabled;         // +0x2F4
    int pad1[0x74 / 4];       // +0x2F8 .. +0x36B
    float appliedDarkness;    // +0x36C
};

inline FreeLODMemoryTask::FreeLODMemoryTask(unsigned int a, unsigned int b)
    : Multithreading::Task(7)
{
    poolA = (void*)b;
    poolB = (void*)a;
}

class IRoomLayout {
public:
    char pad0[0x288];
    unsigned int visibleBits[16];
    void QueueFreeLevelMemory(int level);
};

// From src/World/0x005D0C80_EC_ChunkManager_GetRoomBoundsMin.cpp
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

// From src/World/0x005D2100_CRoom_SetFadeEnabled.cpp
// FUNCTION: 0x005D2100
void CRoom::SetFadeEnabled(bool lit)
{
    fadeEnabled = lit;
    appliedDarkness = -1.0f;
}

// From src/World/0x005D2230_IRoomLayout_QueueFreeLevelMemory.cpp
// FUNCTION: 0x005D2230
void IRoomLayout::QueueFreeLevelMemory(int level)
{
    unsigned int b = visibleBits[level + 4];
    unsigned int a = visibleBits[level + 6];
    ((Multithreading::ThreadManager*)Multithreading::ThreadManager::Get())->QueueTask(
        (Multithreading::Task*)new FreeLODMemoryTask(a, b), 0);
    visibleBits[level + 4] = 0xffffffff;
    visibleBits[level + 6] = 0xffffffff;
}
