// Candidate for 0x0086E090 D3DDriver::D3DGraphicsCapabilitiesDriver::IsShaderModel.

namespace D3DDriver {
class D3DGraphicsCapabilitiesDriver {
public:
    int pad0[59];            // 0x00..0xEB
    unsigned char unkEC;     // 0xEC
    unsigned char vsMajorVer; // 0xED (D3DCAPS9 +0xC5 relative)
    unsigned char unkEE, unkEF, unkF0, unkF1, unkF2, unkF3, unkF4;
    unsigned char psMajorVer; // 0xF5
    bool IsShaderModel(unsigned int version);
};
}

// FUNCTION: 0x0086E090
bool D3DDriver::D3DGraphicsCapabilitiesDriver::IsShaderModel(unsigned int version)
{
    if (vsMajorVer == version && psMajorVer == version)
        return true;
    return false;
}
