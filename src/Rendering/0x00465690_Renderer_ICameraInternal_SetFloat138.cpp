// Candidate for 0x00465690 Renderer::ICameraInternal::SetFloat138. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
struct ICameraInternal {
    int pad0[0x138 / 4];
    float field138;
    void SetFloat138(float value);
};
}
// FUNCTION: 0x00465690
void Renderer::ICameraInternal::SetFloat138(float value)
{
    field138 = value;
}
