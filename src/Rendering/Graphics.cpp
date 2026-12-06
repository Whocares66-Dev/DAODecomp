#include "PCH/GraphicsPCH.h"
#include "Graphics.h"

bool g_forceSimplePixelShader;
bool g_materialGlobalFlag;
bool g_multiProcessorMode;
__m128 g_fogOverrideColor;
float g_fogOverrideIntensity;
float g_fogOverrideCap;
float g_fogOverrideZenith;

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
