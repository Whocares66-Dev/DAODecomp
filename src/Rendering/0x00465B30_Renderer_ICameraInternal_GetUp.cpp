// Candidate for 0x00465B30 Renderer::ICameraInternal::GetUp.

namespace Renderer {
struct ICameraInternal {
    int pad0[0xc4 / 4];
    float unkC4;
    int pad1[(0xd4 - 0xc8) / 4];
    float unkD4;
    int pad2[(0xe4 - 0xd8) / 4];
    float unkE4;
    void GetUp(float* out);
};
}
// FUNCTION: 0x00465B30
void Renderer::ICameraInternal::GetUp(float* out)
{
    float e4 = unkE4;
    float d4 = unkD4;
    out[0] = unkC4;
    out[1] = d4;
    out[2] = e4;
}
