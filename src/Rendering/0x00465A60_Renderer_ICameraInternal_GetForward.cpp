// Candidate for 0x00465A60 Renderer::ICameraInternal::GetForward.

namespace Renderer {
struct ICameraInternal {
    int pad0[0xc8 / 4];
    float row0z;
    int pad1[(0xd8 - 0xcc) / 4];
    float row1z;
    int pad2[(0xe8 - 0xdc) / 4];
    float row2z;
    void GetForward(float* out);
};
}
// FUNCTION: 0x00465A60
void Renderer::ICameraInternal::GetForward(float* out)
{
    float fVar1 = row2z;
    float fVar2 = row1z;
    *out = -row0z;
    out[1] = -fVar2;
    out[2] = -fVar1;
}
