namespace Multithreading {
class Mutex {
public:
    int pad0[8];
    ~Mutex();
};
}

namespace Graphics {
void* GetSubmitDriver();
}

namespace General {
class Token {
public:
    virtual ~Token() {}
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Graphics {
class TextureInternal : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual void Get();
    virtual void BindToStageIfValid(int stage) = 0;
    virtual void BindToStage(int stage) = 0;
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
    Multithreading::Mutex* mutex;
    static int s_totalTextureBytes;
};
}

int Graphics::TextureInternal::s_totalTextureBytes;

// FUNCTION: 0x00554640
Graphics::TextureInternal::~TextureInternal() {
    Multithreading::Mutex* m = mutex;
    if (m != 0) {
        m->~Mutex();
        operator delete(m);
    }
    mutex = 0;
    if (nativeTexture != 0) {
        void* drv = Graphics::GetSubmitDriver();
        typedef void (__thiscall *Fn)(void*, void*);
        Fn f = (Fn)(*(void***)drv)[0xd8 / 4];
        f(drv, nativeTexture);
        nativeTexture = 0;
    }
    s_totalTextureBytes -= registeredMemory;
}
