// Candidate for 0x004656C0 Renderer::ICameraInternal::SetFloat13C. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
struct ICameraInternal {
    int pad0[0x13C / 4];
    float unk13C;
    void SetFloat13C(float value);
};
}
// FUNCTION: 0x004656C0
void Renderer::ICameraInternal::SetFloat13C(float value)
{
    unk13C = value;
}
