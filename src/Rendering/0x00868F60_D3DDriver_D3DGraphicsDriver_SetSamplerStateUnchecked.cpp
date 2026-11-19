struct IDirect3DDevice9;
struct D3DCAPS9;

namespace D3DDriver {

class D3DStateCache {
public:
    void SetSamplerState(int sampler, int type, int value, bool force);
};

class D3DGraphicsDriver {
public:
    int pad0[0xd0 / 4];
    int samplerStateValueTable[11];                 // +0xD0
    int pad1[(0x1ac - 0xd0 - 0x2c) / 4];
    D3DStateCache stateCache;                       // +0x1AC
    static const int s_samplerStateToD3D[12];
    void SetSamplerStateUnchecked(int sampler, int state, int value);
};
}

// FUNCTION: 0x00868F60
void D3DDriver::D3DGraphicsDriver::SetSamplerStateUnchecked(int sampler, int state, int value)
{
    switch (state) {
    case 6:
    case 8:
    case 11:
        break;
    default:
        value = samplerStateValueTable[value];
        break;
    }
    stateCache.SetSamplerState(sampler, s_samplerStateToD3D[state], value, false);
}
