#include "../../include/Graphics/TextureCubeMap.h"

__declspec(noinline) Graphics::TextureInternal::TextureInternal()
{
    nativeTexture = 0;
    registeredMemory = 0;
    flag1C = false;
    mutex = 0;
}

// From src/Rendering/0x005546F0_Graphics_TextureCubeMap_TextureCubeMap.cpp
// FUNCTION: 0x005546F0
Graphics::TextureCubeMap::TextureCubeMap() : Graphics::TextureInternal()
{
    this->kind = 2;
}

// From src/Rendering/0x00554720_Graphics_TextureCubeMap_TextureCubeMap.cpp
// FUNCTION: 0x00554720
Graphics::TextureCubeMap::~TextureCubeMap()
{
}
