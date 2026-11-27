#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace TexManager {
extern bool g_texturePoolEnabled;

class TexturePool {
public:
    void DestroyAll();
    void PreallocateTextures();
    bool Initialize(int arg);
};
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
