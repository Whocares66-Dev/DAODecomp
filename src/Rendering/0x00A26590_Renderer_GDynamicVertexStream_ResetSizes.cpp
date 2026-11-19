// Candidate for 0x00A26590 Renderer::GDynamicVertexStream::ResetSizes. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class GDynamicVertexStream {
public:
    char pad0[0x78];
    int unk78;
    int unk7C;
    char pad1[0xac - 0x80];
    int unkAC;
    int unkB0;
    void ResetSizes();
};
}

// FUNCTION: 0x00A26590
void Renderer::GDynamicVertexStream::ResetSizes()
{
    unk78 = 0;
    unk7C = 0;
    unkAC = 0;
    unkB0 = 0;
}
