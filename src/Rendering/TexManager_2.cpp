namespace TexManager {

class TextureSizeProvider {
public:
    virtual void Unused0();
    virtual void GetSizes(int* a, int* b);
};

class Texture {
public:
    int unk0;
    TextureSizeProvider provider;
};

class TexturePool {
public:
    void DestroyAll();
    void PreallocateTextures();
    bool Initialize(int arg);
    void AddTextureSize(Texture* texture);

    int pad0[0x19];
    int unk64;
    int pooledBytes;
};

}

// From src/Rendering/0x008477B0_TexManager_TexturePool_AddTextureSize.cpp
// FUNCTION: 0x008477B0
void TexManager::TexturePool::AddTextureSize(Texture* texture)
{
    int a = 0;
    int b = 0;
    texture->provider.GetSizes(&a, &b);
    unk64 += a;
    pooledBytes += b;
}
