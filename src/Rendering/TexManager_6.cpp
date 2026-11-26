#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace TexManager {

class TextureManager {
public:
    void SetNextTextureSize(int width, int height);
};

}

namespace TexManager {
extern bool g_texturePoolEnabled;

class TexturePool {
public:
    void DestroyAll();
    void PreallocateTextures();
    bool Initialize(int arg);
};
}

// From src/Rendering/0x00844FB0_TexManager_TextureManager_SetNextTextureSize.cpp
// FUNCTION: 0x00844FB0
void TexManager::TextureManager::SetNextTextureSize(int width, int height)
{
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver* drv = mgr->GetCurrentDriver();
    if (drv != 0) {
        drv->SetTextureLoadSize(width, height);
    }
}

// From src/Rendering/0x00849960_TexManager_TexturePool_Initialize.cpp
// FUNCTION: 0x00849960
bool TexManager::TexturePool::Initialize(int arg)
{
    if (g_texturePoolEnabled) {
        DestroyAll();
        PreallocateTextures();
    }
    return true;
}
