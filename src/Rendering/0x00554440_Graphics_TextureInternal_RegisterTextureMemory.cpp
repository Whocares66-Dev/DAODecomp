namespace General {
class Token {
public:
    virtual ~Token();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Graphics {
class TextureInternal : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual void Get();
    virtual void BindToStageIfValid() = 0;
    virtual void BindToStage() = 0;
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void * GetCurrentScene() = 0;
    virtual void vf2C();
    virtual bool WriteLevel(void*src, int level, int unused);
    virtual bool ReadRect(int *rect, void*buffer, int level, int unused);
    virtual bool WriteRect(int *rect, void*buffer, int level, int unused);
    virtual void CopyRectFrom();
    virtual bool LockTopLevel(int *width, int *height, int *pitch, void **bits);
    virtual bool UnlockTopLevel();
    virtual void vf48();
    virtual void CollectResourceFootprint() = 0;
    virtual void HasDeviceTexture() = 0;
    virtual ~TextureInternal();
    TextureInternal();
    void RegisterTextureMemory();
    int pad8;
    int kind;
    int format;
    void* nativeTexture;
    int registeredMemory;
    bool flag1C;
    void* mutex;
    static int s_totalTextureBytes;
};
}

int Graphics::TextureInternal::s_totalTextureBytes;

// FUNCTION: 0x00554440
void Graphics::TextureInternal::RegisterTextureMemory() {
    int self;
    Graphics::IMemoryFootprint* fp = reinterpret_cast<Graphics::IMemoryFootprint*>(reinterpret_cast<char*>(this) + 4);
    fp->GetMemoryFootprint(&self, &registeredMemory);
    s_totalTextureBytes += registeredMemory;
}
