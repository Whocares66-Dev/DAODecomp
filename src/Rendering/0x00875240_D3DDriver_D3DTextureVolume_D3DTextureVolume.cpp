struct IDirect3DVolumeTexture9 {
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

class TextureVolume : public Graphics::TextureInternal {
public:
    virtual ~TextureVolume();
    virtual void Lock(int level, void* box, void* lockedBox, unsigned int flags) = 0;
    virtual void Unlock(int level) = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
};
}

namespace D3DDriver {
class D3DTextureMixIn {
public:
    virtual void GetTechnique() = 0;
    virtual void vf04() = 0;
    ~D3DTextureMixIn() {}
private:
    int pad0[2];
};

class D3DResetable {
public:
    ~D3DResetable();
    virtual void vf00() = 0;
    virtual void ReleaseForReset(int arg) = 0;
    virtual void OnDeviceReset(int* target) = 0;
    virtual void OnDeviceLost(int unused) = 0;
    virtual void IsLost();
private:
    int pad0[5];
};

class ComReleaser {
public:
    IDirect3DVolumeTexture9* p;
    ~ComReleaser() {
        if (p != 0) {
            p->Release();
        }
    }
};

class D3DTextureVolume : public Graphics::TextureVolume, public D3DTextureMixIn, public D3DResetable {
public:
    virtual ~D3DTextureVolume();
    virtual void BindToStageIfValid(int stage);
    virtual void BindToStage(int stage);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void* GetCurrentScene();
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
    virtual bool HasDeviceTexture();
    virtual void Lock(int level, void* box, void* lockedBox, unsigned int flags);
    virtual void Unlock(int level);
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void GetTechnique();
    virtual void vf04() {}
    virtual void vf00() {}
    virtual void ReleaseForReset(int arg) {}
    virtual void OnDeviceReset(int* target) {}
    virtual void OnDeviceLost(int unused);
    ComReleaser d3dTexture;
};
}

// FUNCTION: 0x00875240
D3DDriver::D3DTextureVolume::~D3DTextureVolume()
{
}
