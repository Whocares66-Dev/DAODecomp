struct IDirect3DVolumeTexture9;

namespace Graphics {
class MemoryFootprintTally {
public:
    void Add(IDirect3DVolumeTexture9* tex, int bytes);
};
}

namespace D3DDriver {
class D3DTextureVolume {
public:
    void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
private:
    int pad0;
    void* footprintVftable;
    int pad1[0x10];
public:
    IDirect3DVolumeTexture9* d3dTexture;
};
}

// FUNCTION: 0x00876160
void D3DDriver::D3DTextureVolume::CollectResourceFootprint(Graphics::MemoryFootprintTally* tally)
{
    typedef void (__thiscall *GetFootprintFn)(void* self, int* a, int* b);
    int lo;
    int hi;
    GetFootprintFn fn = (GetFootprintFn)(*(void***)&footprintVftable)[1];
    fn(&footprintVftable, &hi, &lo);
    tally->Add(d3dTexture, lo);
}
