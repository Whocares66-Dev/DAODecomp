#include <windows.h>
#include <xmmintrin.h>

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
    Vector4f* NormalizeW();
};

class Matrix4x4f {
public:
    static float* MultiplyVector4(float* out, float* matrix, float* v);
};
}

namespace Renderer {
class Viewport {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int GetWidth();
    virtual int GetHeight();
};

class ICameraInternal {
public:
    virtual ~ICameraInternal();
    Viewport* viewport;
    int pad0[(0x40 - 8) / 4];
    float projection[16];
    int pad80[(0xc0 - 0x80) / 4];
    float cameraToWorld[16];
    int pad100[(0x130 - 0x100) / 4];
    float nearDistance;
    float farDistance;
};

class OrthogonalCamera : public Renderer::ICameraInternal {
public:
    void UnprojectScreenPoint(int x, int y, float* nearPoint, float* farPoint);
    int pad2[(0x140 - 0x138) / 4];
    float left;
    float right;
    float bottom;
    float top;
};
}

// FUNCTION: 0x00A25350
void Renderer::OrthogonalCamera::UnprojectScreenPoint(int x, int y, float* nearPoint, float* farPoint) {
    float fxn = (float)x;
    float f = fxn / (float)viewport->GetWidth();
    float nx = (1.0f - f) * left + right * f;
    float fyn = (float)y;
    f = fyn / (float)viewport->GetHeight();
    float ny = (1.0f - f) * top + bottom * f;
    *nearPoint = nx;
    *farPoint = nx;
    nearPoint[1] = ny;
    farPoint[1] = ny;
    nearPoint[2] = nearDistance;
    farPoint[2] = farDistance;

    Math::Vector4f in;
    Math::Vector4f big;
    Math::Vector4f out;
    in.x = nearPoint[0];
    in.y = nearPoint[1];
    in.z = nearPoint[2];
    in.w = 1.0f;
    float* r = Math::Matrix4x4f::MultiplyVector4((float*)&big, cameraToWorld, (float*)&in);
    out.x = r[0];
    out.y = r[1];
    out.z = r[2];
    out.w = r[3];
    out.NormalizeW();
    *(__m128*)nearPoint = *(__m128*)&out;

    in.x = farPoint[0];
    in.y = farPoint[1];
    in.z = farPoint[2];
    in.w = 1.0f;
    r = Math::Matrix4x4f::MultiplyVector4((float*)&big, cameraToWorld, (float*)&in);
    out.x = r[0];
    out.y = r[1];
    out.z = r[2];
    out.w = r[3];
    out.NormalizeW();
    *(__m128*)farPoint = *(__m128*)&out;
}
