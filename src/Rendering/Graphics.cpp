#include "PCH/GraphicsPCH.h"
#include "Graphics.h"

bool g_forceSimplePixelShader;
bool g_materialGlobalFlag;
bool g_multiProcessorMode;
__m128 g_fogOverrideColor;
float g_fogOverrideIntensity;
float g_fogOverrideCap;
float g_fogOverrideZenith;

// FUNCTION: 0x004F6660
unsigned __int64 __cdecl Graphics::ParseMaterialCategory(const wchar_t *token)
{
    if (_wcsicmp(token, L"transparent") == 0)
        return 1ui64;
    if (_wcsicmp(token, L"additive") == 0)
        return 2ui64;
    if (_wcsicmp(token, L"opaque") == 0)
        return 4ui64;
    if (_wcsicmp(token, L"punchthrough") == 0)
        return 8ui64;
    if (_wcsicmp(token, L"debug") == 0)
        return 0x10ui64;
    if (_wcsicmp(token, L"primitive") == 0)
        return 0x20ui64;
    if (_wcsicmp(token, L"emitter") == 0)
        return 0x40ui64;
    if (_wcsicmp(token, L"vista") == 0)
        return 0x80ui64;
    if (_wcsicmp(token, L"Occluder") == 0)
        return 0x100ui64;
    if (_wcsicmp(token, L"terrain") == 0)
        return 0x200ui64;
    if (_wcsicmp(token, L"character") == 0)
        return 0x400ui64;
    if (_wcsicmp(token, L"shadowreceiver") == 0)
        return 0x800ui64;
    if (_wcsicmp(token, L"cloth") == 0)
        return 0x1000ui64;
    if (_wcsicmp(token, L"speedtree") == 0)
        return 0x2000ui64;
    if (_wcsicmp(token, L"static1") == 0)
        return 0x4000ui64;
    if (_wcsicmp(token, L"static2") == 0)
        return 0x8000ui64;
    if (_wcsicmp(token, L"static3") == 0)
        return 0x10000ui64;
    if (_wcsicmp(token, L"static0") == 0)
        return 0x20000ui64;
    if (_wcsicmp(token, L"eye") == 0)
        return 0x40000ui64;
    if (_wcsicmp(token, L"hair") == 0)
        return 0x80000ui64;
    if (_wcsicmp(token, L"weapon") == 0)
        return 0x100000ui64;
    if (_wcsicmp(token, L"sky") == 0)
        return 0x200000ui64;
    if (_wcsicmp(token, L"tooloverlay") == 0)
        return 0x400000ui64;
    if (_wcsicmp(token, L"3dgui") == 0)
        return 0x800000ui64;
    if (_wcsicmp(token, L"face") == 0)
        return 0x1000000ui64;
    if (_wcsicmp(token, L"closeup") == 0)
        return 0x2000000ui64;
    if (_wcsicmp(token, L"2dgui") == 0)
        return 0x4000000ui64;
    if (_wcsicmp(token, L"distortion") == 0)
        return 0x8000000ui64;
    if (_wcsicmp(token, L"prop") == 0)
        return 0x10000000ui64;
    if (_wcsicmp(token, L"emittergroup") == 0)
        return 0x20000000ui64;
    if (_wcsicmp(token, L"MultipassHair") == 0)
        return 0x40000000ui64;
    if (_wcsicmp(token, L"Black") == 0)
        return 0x80000000ui64;
    if (_wcsicmp(token, L"distortion_diffuse") == 0)
        return 0x100000000ui64;
    if (_wcsicmp(token, L"emittersplat") == 0)
        return 0x200000000ui64;
    if (_wcsicmp(token, L"water") == 0)
        return 0x400000000ui64;
    if (_wcsicmp(token, L"transparent_body") == 0)
        return 0x800000000ui64;
    if (_wcsicmp(token, L"StaticBlendFlat") == 0)
        return 0x1000000000ui64;
    if (_wcsicmp(token, L"LowLOD") == 0)
        return 0x2000000000ui64;
    return 0;
}

// FUNCTION: 0x00503120
void Graphics::SetMaterialGlobalFlag(bool value)
{
    g_materialGlobalFlag = value;
}

// FUNCTION: 0x00503130
bool Graphics::GetMaterialGlobalFlag()
{
    return g_materialGlobalFlag;
}
