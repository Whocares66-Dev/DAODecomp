namespace Renderer {
class LightState {
public:
    void ProvideLightProbeCube(void** outData, unsigned int* outSize, void* ambient);
};

class ProbeSource {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64();
    virtual LightState* GetLightState();
};

class RenderContext {
public:
    char pad0[0xe8];
    ProbeSource* probe;
    void* GetCurrentShaderParam();
};

namespace ShadowMaps {
void* __cdecl GetNearPartition();
void* __cdecl GetFarPartition();
}

void* __cdecl GetPreallocatedResource(int index);
void* __cdecl GetColorCurveTextureRef();
}

namespace Graphics {
// FUNCTION: 0x004F8CE0
bool __cdecl ProvideTextureParameter(int usage, void* renderContext, void** outData, unsigned int* outSize)
{
    void* pvVar1;
    switch (usage) {
    case 0x1a: {
        Renderer::LightState* ls = ((Renderer::RenderContext*)renderContext)->probe->GetLightState();
        if (ls == 0)
            goto fail;
        ls->ProvideLightProbeCube(outData, outSize, (char*)renderContext + 0xc0);
        return true;
    }
    case 0x17:
        pvVar1 = Renderer::ShadowMaps::GetNearPartition();
        if (pvVar1 == 0)
            goto fail;
        pvVar1 = (void*)(*(int*)((char*)pvVar1 + 0x6a0) + 0x58);
        break;
    case 0x18:
        pvVar1 = Renderer::ShadowMaps::GetFarPartition();
        if (pvVar1 == 0)
            goto fail;
        pvVar1 = (void*)(*(int*)((char*)pvVar1 + 0x6a0) + 0x58);
        break;
    case 0x14:
        pvVar1 = ((Renderer::RenderContext*)renderContext)->GetCurrentShaderParam();
        break;
    case 0x31:
        pvVar1 = Renderer::GetPreallocatedResource(1);
        pvVar1 = (void*)((char*)pvVar1 + 0x58);
        break;
    case 0x32:
        pvVar1 = Renderer::GetColorCurveTextureRef();
        break;
    default:
        goto fail;
    }
    *outData = pvVar1;
    *outSize = 8;
    return true;
fail:
    return false;
}
}
