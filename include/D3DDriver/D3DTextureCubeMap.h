#pragma once
struct IDirect3DDevice9;
struct D3DGraphicsDriver;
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
}

namespace Graphics {
class TextureInternal : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual ~TextureInternal();
    void RegisterTextureMemory();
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
public:
    unsigned levels;
    int pad0[6];
};
}

namespace Graphics {
class TextureCubeMap : public Graphics::TextureInternal {
public:
    TextureCubeMap();
    virtual ~TextureCubeMap();
    virtual void LockFace(unsigned a1, unsigned a2, unsigned a3, unsigned a4, unsigned a5) = 0;
    virtual void UnlockFace(int face, unsigned level) = 0;
};
}

namespace D3DDriver {
class D3DTextureMixIn {
public:
    D3DTextureMixIn(D3DGraphicsDriver* d) : driver(d), unk2c((int*)((char*)d + 0x1ac)) {}
    virtual int GetTechnique() = 0;
    virtual ~D3DTextureMixIn() = 0;
    D3DGraphicsDriver* driver;
    int* unk2c;
};
}

namespace D3DDriver {
class D3DResetable {
public:
    D3DResetable(D3DGraphicsDriver* d);
    virtual ~D3DResetable();
    virtual void ReleaseForReset(int arg);
    virtual void OnDeviceReset(int* target) = 0;
    virtual void OnDeviceLost(int unused) = 0;
    virtual bool IsLost();
private:
    int pad0[2];
};
}

struct IDirect3DCubeTexture9 {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

namespace Graphics {
class MemoryFootprintTally {
public:
    void Add(IDirect3DCubeTexture9* texture, unsigned int size);
};
}

namespace D3DDriver {
class ComReleaser {
public:
    IDirect3DCubeTexture9* p;
    ~ComReleaser() { if (p) p->Release(); }
};
class D3DTextureCubeMap : public Graphics::TextureCubeMap, private D3DDriver::D3DTextureMixIn, private D3DDriver::D3DResetable {
public:
    virtual ~D3DTextureCubeMap();  // slot 0, 0x00875480
    virtual void BindToStageIfValid(int stage);  // override slot 2, matched, 0x00874A60
    virtual void BindToStage(int stage);  // override slot 3, matched, 0x00874A00
    virtual void vf1C();  /* override slot 7, not yet matched */
    virtual void vf24();  /* override slot 9, not yet matched */
    virtual void* GetCurrentScene();  /* override slot 10, not yet matched, named after Eclipse::IGraphicsInternal::GetCurrentScene */
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);  // override slot 19, matched, 0x00876120
    virtual bool HasDeviceTexture();  // override slot 20, matched, 0x008A4B30
    virtual void LockFace(unsigned a1, unsigned a2, unsigned a3, unsigned a4, unsigned a5);  // override slot 21, matched, 0x00876350
    virtual void UnlockFace(int face, unsigned level);  // override slot 22, matched, 0x00876530
    virtual void GetMemoryFootprint(int* a, int* b);  // override slot 1 of the table at +4, matched, 0x00874FE0
    virtual int GetTechnique();  /* override slot 0 of the table at +36, not yet matched, named after Graphics::MaterialSemantic::GetTechnique */
    virtual void ReleaseForReset(int arg);  /* override slot 1 of the table at +48, not yet matched, named after D3DDriver::D3DTexture2D::ReleaseForReset */
    virtual void OnDeviceReset(int* target);  /* override slot 2 of the table at +48, not yet matched, named after D3DDriver::D3DGraphicsCapabilitiesDriver::OnDeviceReset */
    virtual void OnDeviceLost(int unused);  // override slot 3 of the table at +48, matched, 0x00874D40
    void CreateDeviceTexture(IDirect3DDevice9* device, int, int);
    D3DTextureCubeMap(IDirect3DCubeTexture9* tex, unsigned edge, unsigned levels, unsigned usage,
                      unsigned format, int bpp, int pool, D3DGraphicsDriver* driver);
    unsigned edgeLength;
    IDirect3DCubeTexture9* deviceTexture;
    unsigned usage;
    unsigned format;
    int bytesPerPixel;
    int pool;
};
}


