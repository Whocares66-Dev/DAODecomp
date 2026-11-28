#include "VC8StringOperations.h"
#include "Renderer/FBTextureResource.h"

namespace TexManager
{
class TextureManager
{
  public:
    Multithreading::SynchSafePointer<int> Load(void *name, int flags, unsigned char allowAsync);
    static TextureManager *Get();
};
} // namespace TexManager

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

// From src/Rendering/0x00461E10_Renderer_FBTextureResource_Create.cpp
// FUNCTION: 0x00461E10
bool Renderer::FBTextureResource::Create()
{
    if (text.size() != 0)
    {
        sp = TexManager::TextureManager::Get()->Load(&text, 1, 0);
        if (sp.target != 0)
        {
            this->dirty = 1;
            return true;
        }
    }
    return false;
}
