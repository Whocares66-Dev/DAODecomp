#include "VC8StringOperations.h"
#include "Renderer/FBTextureResource.h"
#include "TexManager/TextureManager.h"

// From
// src/Rendering/0x00461860_Renderer_FBTextureResource_FBTextureResource.cpp
// FUNCTION: 0x00461860
Renderer::FBTextureResource::FBTextureResource(const ECBase::ECString &name) : FrameBufferResource(name, 2), sp(0)
{
    text = name;
}

// From
// src/Rendering/0x004618F0_Renderer_FBTextureResource_FBTextureResource.cpp
namespace Renderer
{
// FUNCTION: 0x004618F0
FBTextureResource::~FBTextureResource()
{
}
} // namespace Renderer
