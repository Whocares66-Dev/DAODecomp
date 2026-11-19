struct IDirect3DCubeTexture9;
struct D3DGraphicsDriver;

namespace Graphics {
class Token {
public:
    virtual ~Token();
};

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b);
};

class TextureInternal : public Token, public IMemoryFootprint {
public:
    virtual ~TextureInternal();
    void RegisterTextureMemory();
    unsigned levels;        // +0x08
    int pad0[6];            // +0x0C .. +0x23
};

class TextureCubeMap : public TextureInternal {
public:
    TextureCubeMap();
    virtual ~TextureCubeMap();
};
}

namespace D3DDriver {
class D3DTextureMixIn {
public:
    D3DTextureMixIn(D3DGraphicsDriver* d) : driver(d), unk2c((int*)((char*)d + 0x1ac)) {}
    virtual ~D3DTextureMixIn();
    D3DGraphicsDriver* driver;  // +0x28
    int* unk2c;                 // +0x2c
};

class D3DResetable {
public:
    D3DResetable(D3DGraphicsDriver* d);
    virtual ~D3DResetable();
    D3DGraphicsDriver* driver;  // +0x04 of this base
    bool lost;
    bool registered;
};

class D3DTextureCubeMap : public Graphics::TextureCubeMap, public D3DTextureMixIn, public D3DResetable {
public:
    D3DTextureCubeMap(IDirect3DCubeTexture9* tex, unsigned edge, unsigned levels, unsigned usage,
                      unsigned format, int bpp, int pool, D3DGraphicsDriver* driver);
    virtual ~D3DTextureCubeMap();
    virtual void GetMemoryFootprint(int* a, int* b);
    unsigned edgeLength;                 // +0x3C
    IDirect3DCubeTexture9* deviceTexture; // +0x40
    unsigned usage;                      // +0x44
    unsigned format;                     // +0x48
    int bytesPerPixel;                   // +0x4C
    int pool;                            // +0x50
};
}

// FUNCTION: 0x00874BD0
D3DDriver::D3DTextureCubeMap::D3DTextureCubeMap(IDirect3DCubeTexture9* tex, unsigned edge, unsigned levels,
                                                unsigned usage, unsigned format, int bpp, int pool,
                                                D3DGraphicsDriver* driver)
    : Graphics::TextureCubeMap(), D3DTextureMixIn(driver), D3DResetable(driver)
{
    edgeLength = edge;
    deviceTexture = tex;
    this->usage = usage;
    this->format = format;
    bytesPerPixel = bpp;
    this->pool = pool;
    this->levels = levels;
    RegisterTextureMemory();
}
