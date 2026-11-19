struct IDirect3DCubeTexture9;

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
class MemoryFootprintTally {
public:
    void Add(IDirect3DCubeTexture9* texture, unsigned int size);
};
}

namespace D3DDriver {
class D3DTextureCubeMap : public General::Token, public Graphics::IMemoryFootprint {
public:
    int pad0[(0x40 - 8) / 4];    // 0x08..0x3F
    IDirect3DCubeTexture9* deviceTexture; // 0x40

    void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
};
}

// FUNCTION: 0x00876120
void D3DDriver::D3DTextureCubeMap::CollectResourceFootprint(Graphics::MemoryFootprintTally* tally)
{
    int a;
    int b;
    GetMemoryFootprint(&a, &b);
    tally->Add(deviceTexture, b);
}
