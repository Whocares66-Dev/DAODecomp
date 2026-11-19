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
    TextureInternal();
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
    int pad8;
    int kind;
    int format;
    void* nativeTexture;
    int registeredMemory;
    bool flag1C;
    void* mutex;
};
}

namespace Graphics {
class TextureVolume : public Graphics::TextureInternal {
public:
    TextureVolume();
    virtual void Lock() = 0;
    virtual void Unlock() = 0;
    virtual ~TextureVolume();
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
};
}

// Callee body (matched at 0x005545F0), kept out-of-line so the call is real.
__declspec(noinline) Graphics::TextureInternal::TextureInternal()
    : nativeTexture(0), registeredMemory(0), flag1C(false), mutex(0)
{
}

// FUNCTION: 0x00554740
Graphics::TextureVolume::TextureVolume()
{
    kind = 3;
}
