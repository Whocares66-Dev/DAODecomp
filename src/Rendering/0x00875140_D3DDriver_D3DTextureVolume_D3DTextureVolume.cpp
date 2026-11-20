struct IDirect3DVolumeTexture9;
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

class TextureVolume : public TextureInternal {
public:
    TextureVolume();
    virtual ~TextureVolume();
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
    D3DGraphicsDriver* driver;
    bool lost;
    bool registered;
};

class D3DTextureVolume : public Graphics::TextureVolume, public D3DTextureMixIn, public D3DResetable {
public:
    D3DTextureVolume(IDirect3DVolumeTexture9* tex, unsigned width, unsigned height, unsigned depth,
                     unsigned levels, unsigned format, unsigned elemSize, D3DGraphicsDriver* gd);
    virtual ~D3DTextureVolume();
    virtual void GetMemoryFootprint(int* a, int* b);
    unsigned width;                      // +0x3C
    unsigned height;                     // +0x40
    unsigned depth;                      // +0x44
    IDirect3DVolumeTexture9* d3dTexture; // +0x48
    unsigned format;                     // +0x4C
    unsigned bytesPerPixel;              // +0x50
};
}

// FUNCTION: 0x00875140
D3DDriver::D3DTextureVolume::D3DTextureVolume(IDirect3DVolumeTexture9* tex, unsigned width, unsigned height,
                                              unsigned depth, unsigned levels, unsigned format,
                                              unsigned elemSize, D3DGraphicsDriver* gd)
    : Graphics::TextureVolume(), D3DTextureMixIn(gd), D3DResetable(gd)
{
    this->width = width;
    this->height = height;
    this->depth = depth;
    d3dTexture = tex;
    this->format = format;
    bytesPerPixel = elemSize;
    this->levels = levels;
    RegisterTextureMemory();
}
