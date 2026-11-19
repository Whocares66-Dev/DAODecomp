// Candidate for 0x00A26600 Renderer::GDynamicVertexStream::SetIndexData. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class GDynamicVertexStream {
public:
    char pad0[0x0c];
    void* unk0C;
    char pad1[0x1c - 0x10];
    int unk1C;
    char pad2[0x89 - 0x20];
    unsigned char unk89;
    void SetIndexData(void* indices, int count);
};
}

// FUNCTION: 0x00A26600
void Renderer::GDynamicVertexStream::SetIndexData(void* indices, int count)
{
    unk0C = indices;
    unk1C = count;
    unk89 = 0;
}
