#pragma once
namespace Multithreading { class Mutex; }
namespace General { class Token { public: virtual ~Token() {} }; }
namespace Graphics {
class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint(int*, int*) = 0; };
class TextureSource { public: virtual void* GetTexture(); int unk4; };
class Embedded { public: virtual void* Get(int); int unk4; };
}
namespace D3DDriver { class D3DStateCache { public: void SetTexture(int, void*, bool); void SetTexture(int, void*); }; }
namespace Graphics {
class TextureInternal : public General::Token, public IMemoryFootprint {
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
    virtual void* GetCurrentScene() = 0;
    virtual void vf2C();
    virtual bool WriteLevel(void*, int, int);
    virtual bool ReadRect(int*, void*, int, int);
    virtual bool WriteRect(int*, void*, int, int);
    virtual bool CopyRectFrom(int, int, int, int, int);
    virtual bool LockTopLevel(int*, int*, int*, void**);
    virtual bool UnlockTopLevel();
    virtual void vf48();
    virtual void CollectResourceFootprint() = 0;
    virtual void HasDeviceTexture() = 0;
    virtual ~TextureInternal();
    TextureInternal();
    void RegisterTextureMemory();
    void LockMutex();
    void UnlockMutex();
    int pad8;
    int kind;
    int format;
    void* nativeTexture;
    int registeredMemory;
    bool flag1C;
    Multithreading::Mutex* mutex;
    char sourceStorage[8];
    D3DDriver::D3DStateCache* stateCache;
    static int s_totalTextureBytes;
};
}

