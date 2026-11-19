// Candidate for 0x0086E610 D3DDriver::D3DStateCache::SetDevice. Check: python tools/daocheck.py <this file>

struct IDirect3DDevice9;

struct D3DCAPS9 {
    int pad0[0x2f];
    unsigned int MaxStreams;   // +0xBC
    int pad1[3];
    unsigned char pad2;        // +0xCC
    unsigned char PixelShaderMajor; // +0xCD
};

namespace D3DDriver {
class D3DStateCache {
public:
    IDirect3DDevice9* device;  // +0
    int pad0[(0x71a4 - 4) / 4];
    int textureStageCount;     // +0x71A4
    int samplerCount;          // +0x71A8
    int streamCount;           // +0x71AC
    void SetDevice(IDirect3DDevice9* dev, const D3DCAPS9* caps);
};
}

// FUNCTION: 0x0086E610
void D3DDriver::D3DStateCache::SetDevice(IDirect3DDevice9* dev, const D3DCAPS9* caps) {
    device = dev;
    textureStageCount = 8;
    int s = (caps->PixelShaderMajor < 2) ? 4 : 16;
    if (s >= 0x10) {
        s = 0x10;
    }
    samplerCount = s;
    unsigned int n = caps->MaxStreams;
    if (n >= 0x10) {
        n = 0x10;
    }
    streamCount = (int)n;
}
