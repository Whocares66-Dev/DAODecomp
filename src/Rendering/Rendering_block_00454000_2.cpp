#include <math.h>
#include <Graphics/GraphicsCapabilitiesDriver.h>
#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)
#include "Renderer/IPartitionUmbraCommander.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/VertexElement.h"  // verified class header (tools/adopt.py)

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

namespace Renderer {

// From src/Rendering/0x00455580_Renderer_ShadowMaps_Create.cpp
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

// From src/Rendering/0x00455AC0_Renderer_GetPreallocatedResource.cpp
// FUNCTION: 0x00455AC0
void* __cdecl GetPreallocatedResource(int index)
{
    void* r = 0;
    if (index > 0 && (unsigned)index <= 1)
        r = ::Renderer::FrameBufferEffects::s_preallocatedResources[index - 1];
    return r;
}

}

// From src/Rendering/0x00457B40_Renderer_CreateFullScreenQuad.cpp
// FUNCTION: 0x00457B40
void Renderer::CreateFullScreenQuad()
{
    if ((int)FrameBufferEffects::s_fullScreenQuad == 0) {
        float v[20];
        GraphicsStructures::VertexElement elems[3];
        int zero = 0;
        elems[0].unk8 = 2;
        elems[0].usage = zero;
        elems[0].unk14 = zero;
        elems[0].unk4 = zero;
        elems[0].stream = zero;
        elems[0].usageIndex = zero;
        elems[1].unk8 = 1;
        elems[1].usage = 5;
        elems[1].unk4 = 0xc;
        elems[1].unk14 = zero;
        elems[1].stream = zero;
        elems[1].usageIndex = zero;
        elems[2].stream = -1;

        struct { unsigned int x,y,z; } dims;
        ((void (__thiscall*)(Graphics::GraphicsDriver*, int*))(*(void***)FrameBufferEffects::s_driver)[0x18 / 4])(FrameBufferEffects::s_driver, (int*)&dims);
        float fw = (float)dims.x;
        float halfW = (float)(0.5 / fw);
        float fh = (float)dims.y;
        float halfH = (float)(0.5 / fh);
        v[0] = -(1.0f / fw + 1.0f);
        v[1] = 1.0f / fh + 1.0f;
        v[2] = 0.0f;
        v[3] = halfW;
        v[4] = halfH;
        v[5] = -(1.0f / fw + 1.0f);
        v[6] = -(1.0f / fh + 1.0f);
        v[7] = 0.0f;
        v[8] = halfW;
        v[9] = halfH + 1.0f;
        v[10] = 1.0f / fw + 1.0f;
        v[11] = 1.0f / fh + 1.0f;
        v[12] = 0.0f;
        v[13] = halfW + 1.0f;
        v[14] = halfH;
        v[15] = 1.0f / fw + 1.0f;
        v[16] = -(1.0f / fh + 1.0f);
        v[17] = 0.0f;
        v[18] = halfW + 1.0f;
        v[19] = halfH + 1.0f;

        void* vb = ((void* (__thiscall*)(Graphics::GraphicsDriver*, float*, int, int, int, int, int))(*(void***)FrameBufferEffects::s_driver)[0x54 / 4])(FrameBufferEffects::s_driver, v, 0x50, 2, 1, 0, 0);
        FrameBufferEffects::s_fullScreenQuadVertexBuffer = vb;

        ECBase::ECDynArray<void*> list(0);
        struct { void* buffer; int offset, stream, stride; } binding;
        binding.buffer = FrameBufferEffects::s_fullScreenQuadVertexBuffer; binding.stream = 0; binding.offset = 0; binding.stride = 20;
        list.push_back(*(void* const*)&binding);

        FrameBufferEffects::s_fullScreenQuad =
            ((void* (__thiscall*)(Graphics::GraphicsDriver*, void*, int, int, int, void*, int))(*(void***)FrameBufferEffects::s_driver)[0x64 / 4])(FrameBufferEffects::s_driver, &list, 4, 1, 0, &elems, 0);
    }
}
