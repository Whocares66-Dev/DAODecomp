namespace D3DDriver {

class D3DStateCache {
public:
    void SetSamplerState(int sampler, int type, int value, bool force);
};

class D3DGraphicsDriver {
public:
    int pad0[0xd0 / 4];
    int samplerStateValueTable[11];   // +0xD0
    int pad1[(0x1ac - 0xfc) / 4];
    D3DStateCache stateCache;         // +0x1AC
    static int s_samplerStateToD3D[12];
    void SetSamplerState(int sampler, int state, int value);
};
}

// FUNCTION: 0x00868F10
void D3DDriver::D3DGraphicsDriver::SetSamplerState(int sampler, int state, int value)
{
    if (sampler != -1) {
        int v;
        switch (state) {
        case 6:
        case 8:
        case 11:
            v = value;
            break;
        default:
            v = samplerStateValueTable[value];
            break;
        }
        stateCache.SetSamplerState(sampler, s_samplerStateToD3D[state], v, false);
    }
}
