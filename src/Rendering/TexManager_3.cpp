namespace TexManager {

class TextureSizeQuery {
public:
    virtual void Reset();
    virtual void QuerySize(int* a, int* b);
};

class Texture {
public:
    int unk0;
    TextureSizeQuery query;
};

class TexturePool {
public:
    void DestroyAll();
    void PreallocateTextures();
    bool Initialize(int arg);
    void SubtractTextureSize(Texture* texture);
    char pad0[0x64];
    int unk64;
    int pooledBytes;
};
}

// From src/Rendering/0x008477F0_TexManager_TexturePool_SubtractTextureSize.cpp
// FUNCTION: 0x008477F0
void TexManager::TexturePool::SubtractTextureSize(TexManager::Texture* texture)
{
    int a = 0;
    int b = 0;
    texture->query.QuerySize(&a, &b);
    unk64 -= a;
    pooledBytes -= b;
}
