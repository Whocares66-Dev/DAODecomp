// Candidate for 0x00465B70 Renderer::ICameraInternal::GetRight.

namespace Math {
struct Vector4f {
    float x, y, z, w;
};
struct Matrix4x4f {
    Vector4f row0;
    Vector4f row1;
    Vector4f row2;
    Vector4f row3;
};
}

namespace Renderer {
struct ICameraInternal {
    int pad0[0xc0 / 4];
    Math::Matrix4x4f cameraToWorld;
    void GetRight(float* out);
};
}
// FUNCTION: 0x00465B70
void Renderer::ICameraInternal::GetRight(float* out)
{
    float a = cameraToWorld.row2.x;
    float b = cameraToWorld.row1.x;
    *out = cameraToWorld.row0.x;
    out[1] = b;
    out[2] = a;
}
