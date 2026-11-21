#include <xmmintrin.h>
#include <math.h>

namespace Math {
class __declspec(align(16)) Matrix4x4f {
public:
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
    static float* __cdecl MultiplyVector4(float* out, float* matrix, float* v);
};

class __declspec(align(16)) Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    Vector4f* NormalizeW();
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

class PerspectiveCamera {
public:
    int unk0;
    Viewport* viewport;
    int pad1[(0xc0 - 8) / 4];
    float cameraToWorld[16];
    int pad2[(0x130 - 0xc0 - 0x40) / 4];
    float nearDistance;
    float farDistance;
    int pad3[2];
    float fieldOfView;
    float aspectRatio;
    float GetAspectCorrection();
    void UnprojectScreenPoint(int x, int y, Math::Vector4f* nearPoint, Math::Vector4f* farPoint);
};

}

// FUNCTION: 0x00A262D0
void Renderer::PerspectiveCamera::UnprojectScreenPoint(int x, int y, Math::Vector4f* nearPoint, Math::Vector4f* farPoint)
{
    float aspect = GetAspectCorrection();
    float yf = (float)y;
    int h = viewport->GetHeight();
    float yt = yf / (float)h;
    float t1 = 1.0f - yt;
    float fy = (float)((t1 - 0.5) * 2.0);
    float xf = (float)x;
    int w = viewport->GetWidth();
    float xt = xf / (float)w;
    float fx = (float)((xt - 0.5) * 2.0);
    float nearD = (nearDistance == 0.0f) ? 0.1f : nearDistance;
    float farD = (farDistance != 0.0f) ? farDistance : 0.1f;
    float hf = (float)(fieldOfView * 0.5);
    float tn = (float)tan((double)hf);
    float halfHeight;
    (volatile float&)halfHeight = nearD * tn;
    float nh = halfHeight;
    float nw = nh * aspectRatio * aspect;

    nearPoint->x = nw * fx;
    nearPoint->y = nh * fy;
    nearPoint->z = -nearD;
    hf = (float)(fieldOfView * 0.5);
    float tf = (float)tan((double)hf);
    (volatile float&)halfHeight = farD * tf;
    float fh = halfHeight;
    float fw = fh * aspectRatio * aspect;
    farPoint->x = fw * fx;
    farPoint->y = fh * fy;
    farPoint->z = -farD;

    __declspec(align(16)) float in[4];
    __declspec(align(16)) float out[4];
    Math::Vector4f tmp;
    in[0] = nearPoint->x;
    in[1] = nearPoint->y;
    in[2] = nearPoint->z;
    in[3] = 1.0f;
    float* result = Math::Matrix4x4f::MultiplyVector4(out, cameraToWorld, in);
    tmp.x = result[0];
    tmp.y = result[1];
    tmp.z = result[2];
    tmp.w = result[3];
    tmp.NormalizeW();
    *(__m128*)nearPoint = *(__m128*)&tmp;

    in[0] = farPoint->x;
    in[1] = farPoint->y;
    in[2] = farPoint->z;
    in[3] = 1.0f;
    result = Math::Matrix4x4f::MultiplyVector4(out, cameraToWorld, in);
    tmp.x = result[0];
    tmp.y = result[1];
    tmp.z = result[2];
    tmp.w = result[3];
    tmp.NormalizeW();
    *(__m128*)farPoint = *(__m128*)&tmp;
}

