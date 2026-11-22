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
namespace Graphics {
class GraphicsDriver {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual GraphicsCapabilitiesDriver* vfA8();
};
}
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

unsigned int __cdecl Renderer::ShadowMaps::GetPartitionMask(int index)
{
    if (index != -1) {
        return 1u << index;
    }
    return 0xffffffff;
}

// FUNCTION: 0x00455580
void Renderer::ShadowMaps::Create()
{
    if (Renderer::FrameBufferEffects::s_started != 0 && (s_flags & 1) == 0) {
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
        Graphics::GraphicsCapabilitiesDriver* info = dev->vfA8();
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
