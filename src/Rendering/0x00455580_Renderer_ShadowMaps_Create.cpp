#include <math.h>

#include <Graphics/GraphicsCapabilitiesDriver.h>
#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)
// These headers carry incompatible local helper declarations. Keep the
// commander's helper names distinct without changing either class layout.
#define Stub PartitionUmbraStub
#define vector PartitionUmbraVector
#include "Renderer/IPartitionUmbraCommander.h"  // verified class header (tools/adopt.py)
#undef vector
#undef Stub

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual Graphics::GraphicsDriver* GetCurrentDriver();
    static D3DGraphicsDriverManager* Get();
};
}

namespace Renderer {



void AddClearedResource(void* effect);

namespace ShadowMaps {
    struct PartitionDescription {
        float range;
        int mapSize;
        int format;
    };

    void SetPartitions(PartitionDescription* descs, unsigned int count);
    unsigned int GetPartitionMask(int index);
    void Create();

    extern Partition* s_partitions;
    extern int s_partitionCount;
    extern int s_activePartitionCount;
    extern int s_detailLevel;
    extern int s_flags;
    extern int s_mapSize;
    extern int s_mapFormat;
    extern int s_mapFormatCopy;
    extern float s_farReachSquared;
    extern int s_nearPartitionIndex;
    extern int s_farPartitionIndex;
    extern unsigned int s_partitionMask;
}

}

unsigned int __cdecl ::Renderer::ShadowMaps::GetPartitionMask(int index)
{
    if (index != -1) {
        return 1u << index;
    }
    return 0xffffffff;
}

// FUNCTION: 0x00455580
void ::Renderer::ShadowMaps::Create()
{
    if (::Renderer::FrameBufferEffects::s_started != 0 && (s_flags & 1) == 0) {
        switch (s_detailLevel) {
        case 3:
            s_mapSize = 0x400;
            break;
        case 1:
        case 2:
            s_mapSize = 0x200;
            break;
        case 0:
            s_flags = s_flags | 1;
            s_partitionCount = 0;
            s_activePartitionCount = 0;
            return;
        }
        D3DDriver::D3DGraphicsDriverManager* drv = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver* dev = drv->GetCurrentDriver();
        Graphics::GraphicsCapabilitiesDriver* info = dev->vfunction42();
        int fmt, nearFmt;
        switch (info->vendor) {
        case 1:
            fmt = 0x20;
            nearFmt = 0x20;
            break;
        default:
            fmt = 9;
            nearFmt = 9;
        }
        int mapSize = s_mapSize;
        s_mapFormat = nearFmt;
        s_mapFormatCopy = fmt;
        PartitionDescription descs[2] = {
            {10.0f, mapSize, nearFmt},
            {sqrtf(s_farReachSquared), mapSize, fmt}
        };
        SetPartitions(descs, 2);
        s_nearPartitionIndex = 0;
        s_farPartitionIndex = 1;
        IPartitionUmbraCommander::EnsureInstance();
        s_flags = s_flags | 5;
        AddClearedResource(*(void**)((char*)s_partitions + 0x6a0));
        AddClearedResource(*(void**)((char*)s_partitions + 0xd70));
    }
    s_partitionMask = GetPartitionMask(1) | GetPartitionMask(0);
}
