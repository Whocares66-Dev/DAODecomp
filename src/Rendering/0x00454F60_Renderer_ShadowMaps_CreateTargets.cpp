#include "Renderer/FBIBindTarget.h"
#define std ECStringStd
#include "ECBase/ECString.h"
#undef std

// Keep the independently verified headers' auxiliary declarations separate.
#define std FilterStd
#define ECBase FilterECBase
#define FrameBufferInstruction FilterFrameBufferInstruction
#include "Renderer/FrameBufferFilter.h"
#undef FrameBufferInstruction
#undef ECBase
#undef std
#define std StageStd
#include "Renderer/FrameBufferStage.h"
#undef std
#include "Renderer/FBRenderTargetResource.h"

// The construction adapter preserves the original temporary's base construction.
struct ShadowMapName : std::wstring {
    __forceinline ShadowMapName(const wchar_t* text) : std::wstring(text) {}
};

__forceinline void SetShadowWidth(Renderer::FBRenderTargetResource* resource, int value) {
    resource->unk2C = value;
}
__forceinline void SetShadowHeight(Renderer::FBRenderTargetResource* resource, int value) {
    resource->unk30 = value;
}

extern ECBase::ECString g_emptyString;

namespace Stub {
void NoOp();
namespace Vector4One {
extern float s_vector[4];
extern int s_guard;
}
}

namespace Renderer {

class FrameBufferEffect {
public:
    virtual void vf00(int flags);
    static FrameBufferEffect* Create(void* name);
    void AddResource(void* resource);
    void AddStage(FrameBufferStage* stage);
};

FBRenderTargetResource* __cdecl CreateFrameBufferResource(const wchar_t* name, int kind);
class ShadowMaps {
public:
    static void ResetPartitions();
    static unsigned int GetPartitionMask(int index);
    class __declspec(align(16)) Partition {
    public:
        Partition();
        ~Partition();
        void SetUmbraCameraParameters(void* settings, void* desc);

    private:
        int pad0[0x670 / 4];
    public:
        int partitionMask;
        int partitionIndex;
    private:
        int pad1[(0x6a0 - 0x678) / 4];
    public:
        FBRenderTargetResource* resource;
        FrameBufferFilter* filter;
    private:
        int pad2[(0x6d0 - 0x6a8) / 4];
    };

    struct PartitionDescription {
        float range;
        int mapSize;
        int format;
    };

    static void SetPartitions(PartitionDescription* descs, unsigned int count);
    static void StopPartition();
    static void CreateTargets();
    static void CreateBlurFilters();
    static Partition* s_partitions;
    static int s_partitionCount;
    static int s_activePartitionCount;
    static PartitionDescription* s_partitionDescriptions;
    static float s_unusedArgument;
    static FrameBufferEffect* s_effect;
};

}

// FUNCTION: 0x00454F60
void Renderer::ShadowMaps::CreateTargets()
{
    if (s_partitions != 0) {
        if (s_effect != 0) {
            s_effect->vf00(1);
            ResetPartitions();
        }
        std::wstring local;
        s_effect = FrameBufferEffect::Create((void*)L"ShadowMap effect");
        FrameBufferStage* stage = new FrameBufferStage(reinterpret_cast<const StageStd::wstring&>(ShadowMapName(L"Binding filters")), 11);
        s_effect->AddStage(stage);
        for (unsigned int i = 0; i < (unsigned int)s_partitionCount; ++i) {
            ECBase::ECString::Format(&local, (unsigned short*)L"ShadowTexture%d", i);
            const wchar_t* name = *(const wchar_t**)reinterpret_cast<ECStringStd::wstring&>(local).buffer;
            if (reinterpret_cast<ECStringStd::wstring&>(local)._Myres < 8) name = reinterpret_cast<ECStringStd::wstring&>(local).buffer;
            FBRenderTargetResource* res = CreateFrameBufferResource(name, 0);
            SetShadowWidth(res, s_partitionDescriptions[i].mapSize);
            SetShadowHeight(res, s_partitionDescriptions[i].mapSize);
            res->SetFormat(s_partitionDescriptions[i].format);
            res->SetDepthFormat(0x1c);
            if (res->Create()) {
                s_effect->AddResource(res);
                s_partitions[i].filter = new FrameBufferFilter(reinterpret_cast<FilterStd::wstring*>(&ShadowMapName(L"Binding filter")), reinterpret_cast<FilterECBase::ECString*>(&g_emptyString));
                s_partitions[i].resource = res;
                FBIBindTarget* bind = new FBIBindTarget(reinterpret_cast<RenderTarget*>(res), 0, 0);
                s_partitions[i].filter->AddInstruction(bind);
                if ((Stub::Vector4One::s_guard & 1) == 0) {
                    Stub::Vector4One::s_guard |= 1;
                    Stub::Vector4One::s_vector[0] = 1.0f;
                    Stub::Vector4One::s_vector[1] = 1.0f;
                    Stub::Vector4One::s_vector[2] = 1.0f;
                    Stub::Vector4One::s_vector[3] = 1.0f;
                    atexit(Stub::NoOp);
                }
                res->SetAutoClear(Stub::Vector4One::s_vector);
                res->unk70 = 3;
                stage->AddFilter(reinterpret_cast<unsigned int>(s_partitions[i].filter));
            }
            s_partitions[i].partitionMask = GetPartitionMask(i);
            s_partitions[i].partitionIndex = i;
        }
        CreateBlurFilters();
    }
}

