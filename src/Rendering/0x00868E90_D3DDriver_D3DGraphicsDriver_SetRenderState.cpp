namespace D3DDriver {

class D3DStateCache {
public:
    void SetRenderState(int state, int value, bool force);
};

class D3DGraphicsDriver {
public:
    int unk0;
    int renderStateValueTable[0x33];
    int samplerStateValueTable[11];
    int pad0[(0x1ac - 0xfc) / 4];
    D3DStateCache stateCache;
    void SetRenderState(int state, int value);
};

}

extern const unsigned int DAT_00b2dc30[67];

// FUNCTION: 0x00868E90
void D3DDriver::D3DGraphicsDriver::SetRenderState(int state, int value)
{
    int v;
    switch (state) {
    case 9:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x20:
    case 0x23:
    case 0x2e:
        v = value;
        break;
    default:
        v = renderStateValueTable[value];
    }
    stateCache.SetRenderState(DAT_00b2dc30[state], v, false);
}
