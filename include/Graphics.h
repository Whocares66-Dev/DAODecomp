#pragma once

#include <wchar.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "Renderer/RenderContext.h"  // verified class header (tools/adopt.py)
#include "Renderer/FBFloat32Resource.h"  // verified class header (tools/adopt.py)
#include "Renderer/ShaderControlBooleans.h"
#include <intrin.h>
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

class Graphics {
public:
    class MaterialParameterBlock;
    class IMemoryFootprint {
    public:
        virtual ~IMemoryFootprint();
        virtual void GetMemoryFootprint(int*, int*) = 0;
    };
    
    class MaterialParam : public IMemoryFootprint {
    public:
        virtual ~MaterialParam();
        virtual void GetMemoryFootprint(int* own, int* children);
        virtual unsigned short GetSamplerIndex();
        virtual void SetSamplerIndex(unsigned short index);
        virtual void vf10(); // Unused GetSamplerName slot.
        virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
        virtual int vf18(); // Parameter kind; MaterialParamRef returns 7.
        virtual void* vf1C(); // Source data for the render context.
        virtual void SetValue(const void* data, unsigned int size, MaterialParameterBlock* block);
        int pad4[6];
        unsigned char flag1C;
        bool flag;
        unsigned short unk1E;
        int usage;
    };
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
    };
    static bool __cdecl IsValidResourceName(const ECBase::ECString& name);
    class ISceneInstance {
    public:
        void GetSkyParameters(void** outData, unsigned int* outSize);
        void GetCloudParameters(void** outData, unsigned int* outSize);
        void GetFogParameters(void** outData, unsigned int* outSize);
        void GetWaterFogParameters(void** outData, int* outSize);
    };
    static bool __cdecl ProvideBufferParameter(int usage, bool flag, void* renderContext, void** outData, unsigned int* outSize);
    static bool __cdecl ProvideShaderParameter(Graphics::MaterialParam* param, Renderer::RenderContext* renderContext, Graphics::MaterialParameterBlock* passBlock);
    static int __stdcall ParseDeviceStateName(ECBase::ECString* name);
    static void SetMaterialGlobalFlag(bool value);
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
    static bool __cdecl CompareRenderablesByZDescending(void* a, void* b);
    static bool g_fogOverrideEnabled;
    static void SetFogOverride(const void* fog_or_null);
    static void SetForceSimplePixelShader(bool enable);
    static bool ProvideTextureParameter(int usage, void* renderContext, void** outData, unsigned int* outSize);
    struct MaterialStateOverride {
        void SetOpacity(float opacity);
    };
    bool SetMaterialOpacity(int id, float opacity);
    static unsigned long long ParseMaterialCategory(const wchar_t* token);
    static unsigned long long ParseMaterialCategories(const wchar_t* list);
    static bool __cdecl ProvideMatrixParameter(int usageId, void* renderContext, void* parameter, int arg4);
    static bool __cdecl ProvideFloatParameter(int usageId, void* renderContext, void* parameter, int arg4);
    static bool ProvideColorParameter(int usageId, void* renderContext, void* parameter, int arg4);
    static bool __cdecl ProvideVector4Parameter(int usageId, void* renderContext, Sink* parameter, int arg4);
    static bool __cdecl ProvideRemoteMaterialParams(int usageId, void* renderContext, void* parameter, int arg4);
    static unsigned int __stdcall ParseDeviceStateValue(void* value);
    static int __stdcall ParseSamplerStateName(void* name);
    static unsigned int __stdcall ParseSamplerStateValue(void* value);
    bool GetMaterialGlobalFlag();
    static void* GetDirectDriver(void);
    static void* GetCurrentDriver();
    static void* GetSubmitDriver();
    static void SetMultiProcessorMode(bool multiProcessor);
    static void SelectRenderThreadDriver(bool threaded);
    static void SetMaterialGlobalFlag(unsigned value);
    void SetMaterialGlobalFlag(int flag);
    int unk0;  // +0x0 own, 2 files; also: Vtbl* vftablePtr (used, 1 files)
    char pad_0004[0x18];  // +0x4 unproven
    bool unk1C;  // +0x1C own, 2 files; also: char dirty (used, 1 files)
    char pad_001D[0x1F];  // +0x1D unproven
    float unk3C;  // +0x3C own, 1 files; also: float frameDelta (used, 1 files), float f3c (used, 1 files)
    double unk40;  // +0x40 own, 1 files
    double field_0x48;  // +0x48 used, 1 files [thin]
    char pad_0050[0x64];  // +0x50 unproven
    union { void* unkB4; void* driverB4; };  // +0xB4: direct driver
    void* unkB8;  // +0xB8: threaded driver
    union { void* unkBC; void* driverBC; };  // +0xBC: current render driver
    union { void* unkC0; void* submitDriver; };  // +0xC0: submit driver
};
