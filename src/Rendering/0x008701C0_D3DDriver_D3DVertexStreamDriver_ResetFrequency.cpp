// Candidate for 0x008701C0 D3DDriver::D3DVertexStreamDriver::ResetFrequency. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DStateCache {
public:
    void SetStreamSourceFreq(int stream, int setting, bool force);
};

class D3DVertexStreamDriver {
public:
    static void __stdcall ResetFrequency(D3DStateCache* cache, int stream);
};
}

// FUNCTION: 0x008701C0
void __stdcall D3DDriver::D3DVertexStreamDriver::ResetFrequency(D3DStateCache* cache, int stream)
{
    cache->SetStreamSourceFreq(stream, 1, false);
}
