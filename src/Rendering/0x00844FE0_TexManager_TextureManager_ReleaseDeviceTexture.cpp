namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
void* __cdecl GetSubmitDriver();
}

namespace TexManager {

class TexturePool {
public:
    void ReleaseTexture(void* texture);
};

class TextureManager : public Graphics::IMemoryFootprint {
public:
    virtual ~TextureManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    int pad0[0x9c / 4];
    TexturePool* texturePool;
    void ReleaseDeviceTexture(void* texture);
};

}

// FUNCTION: 0x00844FE0
void TexManager::TextureManager::ReleaseDeviceTexture(void* texture)
{
    if (texture != 0) {
        if (*((unsigned char*)texture + 0x1c) != 0) {
            texturePool->ReleaseTexture(texture);
            return;
        }
        void* drv = Graphics::GetSubmitDriver();
        if (drv != 0) {
            typedef void (__thiscall *Fn)(void*, void*);
            Fn fn = (Fn)(*(void***)drv)[49];
            fn(drv, texture);
        }
    }
}
