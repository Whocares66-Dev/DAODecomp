#pragma once

#include <wchar.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "Renderer/RenderContext.h"  // verified class header (tools/adopt.py)
#include "Renderer/ShaderControlBooleans.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "Math/VectorUA4f.h"
namespace Renderer {
class LightState {
public:
    void ProvideLightParams(void* node, void** outData, unsigned int* outSize, void* ambient);
    void ProvideLightProbeIrradiance(void* node, void** outData, unsigned int* outSize, void* ambient);
    void SetShaderControlBooleans(void* booleans, bool asFloat);
    void ProvideLightProbeCube(void** outData, unsigned int* outSize, void* ambient);
};
}

namespace ECBase { class ECString; }

struct Vec4;

class Sink {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void Set(Vec4* v, int size, int arg);
};

// The free functions and the few helper classes of namespace Graphics that nothing else declares yet.
namespace Graphics {
    class MaterialParameterBlock;
    class MaterialParam;
    class IAnimatable { public: virtual void vf0(); };
    class IRenderable { public: virtual void vf0(); };
    class IBaseObject { public: virtual void vf0(); };
    class IRenderableNode {
    public:
        virtual void vf00();
        virtual void vf01();
        virtual void vf02();
        virtual void vf03();
        virtual void vf04();
        virtual void vf05();
        virtual void* vf06();
        virtual void vf07();
        virtual void vf08();
        virtual void vf09();
        virtual void vf0A();
        virtual void vf0B();
        virtual void vf0C();
        virtual void vf0D();
        virtual Graphics::IBaseObject* GetOwnerObject();
        virtual void vf0F();
        virtual void vf10();
        virtual void vf11();
        virtual void vf12();
        virtual void vf13();
        virtual void vf14();
        virtual void vf15();
        virtual void vf16();
        virtual void vf17();
        virtual void vf18();
        virtual void vf19();
        virtual Renderer::LightState* GetLightState();
        int pad4[8];
        unsigned flags;                                  // +0x24
        void SyncUmbraProperties(unsigned oldFlags);     // 0x0053AD40
    };
    bool __cdecl IsValidResourceName(const ECBase::ECString& name);
    class ISceneInstance {
    public:
        void GetSkyParameters(void** outData, unsigned int* outSize);
        void GetCloudParameters(void** outData, unsigned int* outSize);
        void GetFogParameters(void** outData, unsigned int* outSize);
        void GetWaterFogParameters(void** outData, int* outSize);
    };
    bool __cdecl ProvideBufferParameter(int usage, bool flag, void* renderContext, void** outData, unsigned int* outSize);
    bool __cdecl ProvideShaderParameter(Graphics::MaterialParam* param, Renderer::RenderContext* renderContext, Graphics::MaterialParameterBlock* passBlock);
    int __stdcall ParseDeviceStateName(ECBase::ECString* name);
    void SetMaterialGlobalFlag(bool value);
    struct __declspec(align(16)) Vec3 {
            float x;
            float y;
            float z;
        };
    class Renderable {
        public:
            virtual void vf00();
            virtual void vf04();
            virtual void vf08();
            virtual Vec3* GetPosition(Vec3* out);
        };
    bool __cdecl CompareRenderablesByZDescending(void* a, void* b);
    bool g_fogOverrideEnabled;
    void SetFogOverride(const void* fog_or_null);
    void SetForceSimplePixelShader(bool enable);
    bool ProvideTextureParameter(int usage, void* renderContext, void** outData, unsigned int* outSize);
    class MaterialStateOverride;
    unsigned long long ParseMaterialCategory(const wchar_t* token);
    unsigned long long ParseMaterialCategories(const wchar_t* list);
    bool __cdecl ProvideMatrixParameter(int usageId, void* renderContext, void* parameter, int arg4);
    bool __cdecl ProvideFloatParameter(int usageId, void* renderContext, void* parameter, int arg4);
    bool ProvideColorParameter(int usageId, void* renderContext, void* parameter, int arg4);
    bool __cdecl ProvideVector4Parameter(int usageId, void* renderContext, Sink* parameter, int arg4);
    bool __cdecl ProvideRemoteMaterialParams(int usageId, void* renderContext, void* parameter, int arg4);
    unsigned int __stdcall ParseDeviceStateValue(void* value);
    int __stdcall ParseSamplerStateName(void* name);
    unsigned int __stdcall ParseSamplerStateValue(void* value);
    bool GetMaterialGlobalFlag();
    void* GetDirectDriver(void);
    void* GetCurrentDriver();
    class GraphicsDriver;
    GraphicsDriver* GetSubmitDriver();
    void SetMultiProcessorMode(bool multiProcessor);
    void SelectRenderThreadDriver(bool threaded);
    void SetMaterialGlobalFlag(unsigned value);
    void __stdcall SetMaterialGlobalFlag(int flag);
}
