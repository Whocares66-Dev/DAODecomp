#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialArtEffectTexture.h"

// FUNCTION: 0x00508C10
Graphics::MaterialArtEffectTexture::MaterialArtEffectTexture()
{
}

// FUNCTION: 0x00508C80
Graphics::MaterialArtEffectTexture::~MaterialArtEffectTexture()
{
}

// FUNCTION: 0x00508CF0
void Graphics::MaterialArtEffectTexture::GetMemoryFootprint(int *bytes, int *extra)
{
    *bytes = 0x6c;
}

// FUNCTION: 0x00508D00
void Graphics::MaterialArtEffectTexture::SetEffectSource(const ECBase::ECString *effectName,
                                                         const ECBase::ECString *resourceName)
{
    this->effectName = *effectName;
    this->resourceName = *resourceName;
}
