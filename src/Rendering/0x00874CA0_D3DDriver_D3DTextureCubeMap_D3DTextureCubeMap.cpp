struct IDirect3DCubeMapTexture9 {
    virtual long __stdcall QueryInterface(void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

namespace Graphics {
class MemoryFootprintTally;
}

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

class TextureInternal : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual ~TextureInternal();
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
    virtual bool WriteLevel(void* src, int level, int unused);
    virtual bool ReadRect(int* rect, void* buffer, int level, int unused);
    virtual bool WriteRect(int* rect, void* buffer, int level, int unused);
    virtual void CopyRectFrom();
    virtual bool LockTopLevel(int* width, int* height, int* pitch, void** bits);
    virtual bool UnlockTopLevel();
    virtual void vf48();
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally) = 0;
    virtual bool HasDeviceTexture() = 0;
private:
    int pad0[7];
};

class TextureCubeMap : public Graphics::TextureInternal {
public:
    virtual ~TextureCubeMap();
    virtual void LockFace(unsigned a1, unsigned a2, unsigned a3, unsigned a4, unsigned a5) = 0;
    virtual void UnlockFace(int face, unsigned level) = 0;
};
}

namespace D3DDriver {
class D3DTextureMixIn {
public:
    virtual int GetTechnique() = 0;
    virtual ~D3DTextureMixIn() = 0;
private:
    int pad0[2];
};
inline D3DTextureMixIn::~D3DTextureMixIn() {}

class D3DResetable {
public:
    virtual ~D3DResetable();
    virtual void ReleaseForReset(int arg);
    virtual void OnDeviceReset(int* target) = 0;
    virtual void OnDeviceLost(int unused) = 0;
    virtual bool IsLost();
private:
    int pad0[3];
};

class ComReleaser {
public:
    IDirect3DCubeMapTexture9* p;
    ~ComReleaser() {
        if (p != 0) {
            p->Release();
        }
    }
};

class D3DTextureCubeMap : public Graphics::TextureCubeMap, public D3DTextureMixIn, public D3DResetable {
public:
    virtual ~D3DTextureCubeMap();
    virtual void BindToStageIfValid(int stage);
    virtual void BindToStage(int stage);
    virtual void* GetCurrentScene();
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
    virtual bool HasDeviceTexture();
    virtual void LockFace(unsigned a1, unsigned a2, unsigned a3, unsigned a4, unsigned a5);
    virtual void UnlockFace(int face, unsigned level);
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual int GetTechnique();
    virtual void ReleaseForReset(int arg);
    virtual void OnDeviceReset(int* target);
    virtual void OnDeviceLost(int unused);
    ComReleaser d3dTexture;
    int pad1[4];
};
}

// FUNCTION: 0x00874CA0
D3DDriver::D3DTextureCubeMap::~D3DTextureCubeMap()
{
}
