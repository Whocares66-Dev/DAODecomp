// Candidate for 0x00465670 Renderer::ICameraInternal::SetNearFar.

namespace Renderer {
struct ICameraInternal {
    int pad0[0x30 / 4];
    unsigned char projectionDirty;
    unsigned char pad31;
    unsigned char pad32;
    unsigned char pad33;
    int pad34[(0x130 - 0x34) / 4];
    float nearDistance;
    float farDistance;
    void SetNearFar(float nearValue, float farValue);
};
}
// FUNCTION: 0x00465670
void Renderer::ICameraInternal::SetNearFar(float nearValue, float farValue)
{
    projectionDirty = 1;
    nearDistance = nearValue;
    farDistance = farValue;
}
