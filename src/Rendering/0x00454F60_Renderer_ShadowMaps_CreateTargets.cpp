// FrameBufferStage.h and FrameBufferFilter.h redefine std::wstring,
// std::vector, and FrameBufferInstruction incompatibly. Keep their needed
// declarations here; the stage header also lacks wstring(const wchar_t*).
#include "Renderer/FBIBindTarget.h"
namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    wchar_t buf[8];
    unsigned int size;
    unsigned int capacity;

};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    __forceinline ECString(const wchar_t* s) : std::wstring(s) {}
    static void Format(void* dest, unsigned short* format, ...);
};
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

class FBRenderTargetResource {
public:
    virtual ~FBRenderTargetResource();
    virtual bool Create();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void SetFormat(int format);
    virtual void SetDepthFormat(int format);
    void SetAutoClear(float* color);
private:
    int pad0[(0x2c - 4) / 4];
public:
    __forceinline void SetWidth(int value) { field2C = value; }
    __forceinline void SetHeight(int value) { field30 = value; }
    int field2C;
    int field30;
private:
    int pad1[(0x70 - 0x34) / 4];
public:
    int field70;
};

class FrameBufferFilter {
public:
    FrameBufferFilter(const std::wstring& name, ECBase::ECString* material);
    void AddInstruction(void* instruction);
private:
    int pad0[0x38 / 4];
};

class FrameBufferStage {
public:
    FrameBufferStage(const std::wstring& n, int e);
    void AddFilter(FrameBufferFilter* filter);
private:
    int pad0[0x38 / 4];
};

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
        FrameBufferStage* stage = new FrameBufferStage(ECBase::ECString(L"Binding filters"), 11);
        s_effect->AddStage(stage);
        for (unsigned int i = 0; i < (unsigned int)s_partitionCount; ++i) {
            ECBase::ECString::Format(&local, (unsigned short*)L"ShadowTexture%d", i);
            const wchar_t* name = *(const wchar_t**)local.buf;
            if (local.capacity < 8) name = local.buf;
            FBRenderTargetResource* res = CreateFrameBufferResource(name, 0);
            res->SetWidth(s_partitionDescriptions[i].mapSize);
            res->SetHeight(s_partitionDescriptions[i].mapSize);
            res->SetFormat(s_partitionDescriptions[i].format);
            res->SetDepthFormat(0x1c);
            if (res->Create()) {
                s_effect->AddResource(res);
                s_partitions[i].filter = new FrameBufferFilter(ECBase::ECString(L"Binding filter"), &g_emptyString);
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
                res->field70 = 3;
                stage->AddFilter(s_partitions[i].filter);
            }
            s_partitions[i].partitionMask = GetPartitionMask(i);
            s_partitions[i].partitionIndex = i;
        }
        CreateBlurFilters();
    }
}

