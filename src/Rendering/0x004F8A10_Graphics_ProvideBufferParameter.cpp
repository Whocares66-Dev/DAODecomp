#include "Renderer/RenderContext.h"
#include "Renderer/ShaderControlBooleans.h"
// Candidate for 0x004F8A10 Graphics::ProvideBufferParameter.

namespace Renderer {
class LightState {
public:
    void ProvideLightParams(void* node, void** outData, unsigned int* outSize, void* ambient);
    void ProvideLightProbeIrradiance(void* node, void** outData, unsigned int* outSize, void* ambient);
    void SetShaderControlBooleans(void* booleans, bool asFloat);
};
namespace ShadowMaps {
    void* __cdecl GetCurrentPartition();
    extern char s_shaderBuffer[0x90];
}
}

namespace SpeedTree {
void __cdecl GetInstanceLeafAngles(void* instance, void** outData, unsigned int* outSize);
void __cdecl GetInstanceWindMatrices(void* instance, void** outData, unsigned int* outSize);
}

namespace Graphics {
class IBaseObject;
class IAnimatable;
class IRenderable;
class IRenderableNode;
class ISceneInstance {
public:
    void GetSkyParameters(void** outData, unsigned int* outSize);
    void GetCloudParameters(void** outData, unsigned int* outSize);
    void GetFogParameters(void** outData, unsigned int* outSize);
    void GetWaterFogParameters(void** outData, int* outSize);
};
bool __cdecl ProvideBufferParameter(int usage, bool flag, void* renderContext, void** outData, unsigned int* outSize);
}
namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02();
    virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08();
    virtual Graphics::ISceneInstance* GetCurrentScene();
};
}

class Graphics::IAnimatable { public: virtual void vf0(); };
class Graphics::IRenderable { public: virtual void vf0(); };
class Graphics::IBaseObject { public: virtual void vf0(); };
namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {
public:
    char pad0[0x2fc - 12];
    bool unk2FC;
};
}

class Graphics::IRenderableNode {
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

extern Eclipse::IGraphicsInternal* g_graphics;
extern bool g_depthPassColorWrite;

// FUNCTION: 0x004F8A10
bool __cdecl Graphics::ProvideBufferParameter(int usage, bool flag, void* renderContext, void** outData, unsigned int* outSize)
{
    switch (usage) {
    case 0x12:
        *outData = *(void**)(*(char**)((char*)renderContext + 0xe4) + 0x1b0);
        *outSize = (unsigned int)*(unsigned short*)(*(char**)((char*)renderContext + 0xe4) + 0x1b4) << 4;
        return true;
    case 0x2c: {
        Eclipse::IGraphicsInternal* g = g_graphics;
        g->GetCurrentScene()->GetSkyParameters(outData, outSize);
        return true;
    }
    case 0x2d: {
        Eclipse::IGraphicsInternal* g = g_graphics;
        g->GetCurrentScene()->GetCloudParameters(outData, outSize);
        return true;
    }
    case 0x2e: {
        Eclipse::IGraphicsInternal* g = g_graphics;
        g->GetCurrentScene()->GetFogParameters(outData, outSize);
        return true;
    }
    case 0x2f: {
        Eclipse::IGraphicsInternal* g = g_graphics;
        g->GetCurrentScene()->GetWaterFogParameters(outData, (int*)outSize);
        return true;
    }
    case 0x11: {
        Graphics::IRenderableNode* e8 = (Graphics::IRenderableNode*)*(void**)((char*)renderContext + 0xe8);
        Renderer::LightState* pLVar2 = (Renderer::LightState*)e8->GetLightState();
        if (pLVar2 != 0) {
            pLVar2->ProvideLightParams(*(void**)((char*)renderContext + 0xe8), outData, outSize, (char*)renderContext + 0xc0);
            return true;
        }
        break;
    }
    case 0x1b: {
        Renderer::LightState* pLVar2 = (Renderer::LightState*)((Graphics::IRenderableNode*)*(void**)((char*)renderContext + 0xe8))->GetLightState();
        if (pLVar2 != 0) {
            pLVar2->ProvideLightProbeIrradiance(*(void**)((char*)renderContext + 0xe8), outData, outSize, (char*)renderContext + 0xc0);
            return true;
        }
        break;
    }
    case 0x1c:
        SpeedTree::GetInstanceWindMatrices(*(void**)((char*)renderContext + 0xec), outData, outSize);
        return true;
    case 0x1d:
        SpeedTree::GetInstanceLeafAngles(*(void**)((char*)renderContext + 0xec), outData, outSize);
        return true;
    case 0x16: {
        void* pvVar3 = Renderer::ShadowMaps::GetCurrentPartition();
        if (pvVar3 != 0) {
            *outData = (char*)pvVar3 + 0x40;
            *outSize = 0x40;
            return true;
        }
        break;
    }
    case 0x19:
        *outData = Renderer::ShadowMaps::s_shaderBuffer;
        *outSize = 0x90;
        return true;
    case 0x14: {
        void* pvVar3 = (void*)((Renderer::RenderContext*)renderContext)->GetCurrentShaderParam();
        *outData = pvVar3;
        return true;
    }
    case 0x15: {
        Renderer::LightState* pLVar2 = (Renderer::LightState*)((Graphics::IRenderableNode*)*(void**)((char*)renderContext + 0xe8))->GetLightState();
        Renderer::ShaderControlBooleans* sb = (Renderer::ShaderControlBooleans*)((Graphics::IRenderableNode*)*(void**)((char*)renderContext + 0xe8))->vf06();
        if (pLVar2 != 0) {
            pLVar2->SetShaderControlBooleans(sb, flag);
        }
        Graphics::IBaseObject* owner = ((Graphics::IRenderableNode*)*(void**)((char*)renderContext + 0xe8))->GetOwnerObject();
        GraphicsStructures::Object* object = static_cast<GraphicsStructures::Object*>(owner);
        sb->SetBoolean(4, flag, object->unk2FC);
        sb->SetBoolean(5, flag, g_depthPassColorWrite);
        sb->GetData(outData, outSize);
        return true;
    }
    }
    return false;
}
