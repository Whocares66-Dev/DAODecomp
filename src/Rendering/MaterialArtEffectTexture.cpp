#include "../../include/Graphics/MaterialArtEffectTexture.h"

// From src/Rendering/0x00508C10_Graphics_MaterialArtEffectTexture_MaterialArtEffectTexture.cpp
// FUNCTION: 0x00508C10
Graphics::MaterialArtEffectTexture::MaterialArtEffectTexture()
{
}

// From src/Rendering/0x00508C80_Graphics_MaterialArtEffectTexture_MaterialArtEffectTexture.cpp
// FUNCTION: 0x00508C80
Graphics::MaterialArtEffectTexture::~MaterialArtEffectTexture()
{
}

// From src/Rendering/0x00508CF0_Graphics_MaterialArtEffectTexture_GetMemoryFootprint.cpp
// FUNCTION: 0x00508CF0
void Graphics::MaterialArtEffectTexture::GetMemoryFootprint(unsigned int *bytes, unsigned int *extra)
{
    *bytes = 0x6c;
}

// From src/Rendering/0x00508D00_Graphics_MaterialArtEffectTexture_SetEffectSource.cpp
// FUNCTION: 0x00508D00
void Graphics::MaterialArtEffectTexture::SetEffectSource(const void* effectName, const void* resourceName)
{
    this->effectName = *(const std::wstring*)effectName;
    this->resourceName = *(const std::wstring*)resourceName;
}
