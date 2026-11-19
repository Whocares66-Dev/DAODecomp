// Candidate for 0x0086E0C0 D3DDriver::D3DGraphicsCapabilitiesDriver::SupportsShaderModel. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DGraphicsCapabilitiesDriver {
public:
    int pad0[0xed / 4];
    unsigned char pad2;
    unsigned char unkED;
    unsigned char pad1[7];
    unsigned char unkF5;
    bool SupportsShaderModel(unsigned int version);
};
}

// FUNCTION: 0x0086E0C0
bool D3DDriver::D3DGraphicsCapabilitiesDriver::SupportsShaderModel(unsigned int version)
{
    if (unkED >= version && unkF5 >= version)
        return true;
    return false;
}
