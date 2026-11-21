#include "../../include/Graphics/TextureVolume.h"

__declspec(noinline) Graphics::TextureInternal::TextureInternal()
    : nativeTexture(0), registeredMemory(0), flag1C(false), mutex(0)
{
}

// From src/Rendering/0x00554740_Graphics_TextureVolume_TextureVolume.cpp
// FUNCTION: 0x00554740
Graphics::TextureVolume::TextureVolume()
{
    kind = 3;
}

// From src/Rendering/0x00554770_Graphics_TextureVolume_TextureVolume.cpp
// FUNCTION: 0x00554770
Graphics::TextureVolume::~TextureVolume()
{
}
