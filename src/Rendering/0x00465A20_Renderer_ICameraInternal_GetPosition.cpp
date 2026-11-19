// Candidate for 0x00465A20 Renderer::ICameraInternal::GetPosition.

namespace Renderer {
struct ICameraInternal {
    int pad0[0xcc / 4];
    float unkCC;
    int pad1[(0xdc - 0xd0) / 4];
    float unkDC;
    int pad2[(0xec - 0xe0) / 4];
    float unkEC;
    void GetPosition(float* out);
};
}
// FUNCTION: 0x00465A20
void Renderer::ICameraInternal::GetPosition(float* out)
{
    float a = unkEC;
    float b = unkDC;
    out[0] = unkCC;
    out[1] = b;
    out[2] = a;
}
