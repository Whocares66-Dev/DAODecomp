// Candidate for 0x004656D0 Renderer::ICameraInternal::GetOrientation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Math {
struct Matrix4x4f {
    void ToQuaternion(float* outQuat, float scale);
};
}

namespace Renderer {
struct ICameraInternal {
    int pad0[0x80 / 4];
    Math::Matrix4x4f view;
    void GetOrientation(float* outQuat);
};
}

// FUNCTION: 0x004656D0
void Renderer::ICameraInternal::GetOrientation(float* outQuat)
{
    view.ToQuaternion(outQuat, 1.0f);
}
