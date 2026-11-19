namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b);
};
}

namespace TexManager {

class TextureManager : public Graphics::IMemoryFootprint {
public:
    virtual ~TextureManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    int pad0[0x9c / 4];
    void* texturePool;
    int pad1[(0xd0 - 0xa4) / 4];
    TextureManager();
    static TextureManager* Get();
    static TextureManager* s_instance;
};

}

extern unsigned char g_textureManagerCreated;

// FUNCTION: 0x008472C0
TexManager::TextureManager* TexManager::TextureManager::Get()
{
    TextureManager* result = s_instance;
    if (s_instance == 0) {
        result = new TextureManager();
        s_instance = result;
    }
    g_textureManagerCreated = 1;
    return result;
}
