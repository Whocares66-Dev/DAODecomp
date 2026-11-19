namespace TexManager {
extern bool g_texturePoolEnabled;

class TexturePool {
public:
    void DestroyAll();
    void PreallocateTextures();
    bool Initialize(int arg);
};
}

// FUNCTION: 0x00849960
bool TexManager::TexturePool::Initialize(int arg)
{
    if (g_texturePoolEnabled) {
        DestroyAll();
        PreallocateTextures();
    }
    return true;
}
