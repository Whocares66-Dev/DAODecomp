// Candidate for 0x00844FB0 TexManager::TextureManager::SetNextTextureSize.

#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace TexManager {

class TextureManager {
public:
    void SetNextTextureSize(int width, int height);
};

}

// FUNCTION: 0x00844FB0
void TexManager::TextureManager::SetNextTextureSize(int width, int height)
{
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver* drv = mgr->GetCurrentDriver();
    if (drv != 0) {
        drv->SetTextureLoadSize(width, height);
    }
}
