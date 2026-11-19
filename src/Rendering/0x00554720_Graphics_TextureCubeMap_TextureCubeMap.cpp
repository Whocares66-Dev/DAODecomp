// Candidate for 0x00554720 Graphics::TextureCubeMap::~TextureCubeMap. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace General {
class Token {
public:
    virtual ~Token();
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
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class TextureInternal : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual ~TextureInternal();
    int unk8;
    int kind;
    int format;
    void* nativeTexture;
    int registeredMemory;
    void* mutex;
};

class TextureCubeMap : public Graphics::TextureInternal {
public:
    virtual void LockFace() = 0;
    virtual void UnlockFace() = 0;
    virtual ~TextureCubeMap();
    virtual void vf1C() = 0;
    virtual void vf24() = 0;
};
}

// FUNCTION: 0x00554720
Graphics::TextureCubeMap::~TextureCubeMap()
{
}
