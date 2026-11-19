struct IDirect3DTexture9;

namespace Graphics {
class MemoryFootprintTally {
public:
    void Add(IDirect3DTexture9* texture, int bytes);
};

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace General {
class Token {
public:
    virtual ~Token();
};
}

namespace D3DDriver {
class D3DTexture2D : public General::Token, public Graphics::IMemoryFootprint {
public:
    int pad0[0x11];
    IDirect3DTexture9* deviceTexture;
    void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
};
}

// FUNCTION: 0x008760E0
void D3DDriver::D3DTexture2D::CollectResourceFootprint(Graphics::MemoryFootprintTally* tally)
{
    int bytes;
    int unused;
    GetMemoryFootprint(&unused, &bytes);
    tally->Add(deviceTexture, bytes);
}
