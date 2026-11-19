#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x, y, z, w;
    static void* __cdecl DivideXYZ(void* out, void* v, float s);
};

__declspec(align(16)) struct Row4 {
    float x, y, z, w;
};

struct Matrix4x4f {
    Row4 row0;
    Row4 row1;
    Row4 row2;
    Row4 row3;
    Matrix4x4f* Transpose(Matrix4x4f* out);
    static void* __cdecl MultiplyVector4(void* out, void* matrix, void* v);
};
}

namespace Renderer {
class RenderContext {
public:
    char pad0[0xf0];
    __m128 viewRows[4];        // +0xF0 (float[16])
    Math::Vector4f cameraPos;  // +0x130
    bool unk140;               // +0x140
    void* GetCameraPosition();
};
}

// FUNCTION: 0x00465F50
void* Renderer::RenderContext::GetCameraPosition()
{
    if (!unk140) {
        Math::Row4 neg;
        Math::Matrix4x4f tr;
        Math::Matrix4x4f m;
        float saved = cameraPos.w;
        *(__m128*)&m.row0 = viewRows[0];
        *(__m128*)&m.row1 = viewRows[1];
        m.row0.w = 0.0f;
        *(__m128*)&m.row2 = viewRows[2];
        m.row1.w = 0.0f;
        *(__m128*)&m.row3 = viewRows[3];
        m.row2.w = 0.0f;
        Math::Matrix4x4f* t = m.Transpose(&tr);
        *(__m128*)&m.row0 = *(__m128*)&t->row0;
        *(__m128*)&m.row1 = *(__m128*)&t->row1;
        *(__m128*)&m.row2 = *(__m128*)&t->row2;
        *(__m128*)&m.row3 = *(__m128*)&t->row3;
        float* v = (float*)viewRows;
        Math::Vector4f* pos = &cameraPos;
        pos->x = v[3];
        pos->y = v[7];
        pos->z = v[11];
        pos->w = v[15];
        neg.x = -pos->x;
        neg.y = -pos->y;
        neg.z = -pos->z;
        neg.w = *(volatile float*)&pos->w;
        if (pos != (Math::Vector4f*)&neg) {
            *pos = *(Math::Vector4f*)&neg;
        }
        Math::Vector4f* p = (Math::Vector4f*)Math::Matrix4x4f::MultiplyVector4(&neg, &m, pos);
        if (pos != p) {
            *pos = *p;
        }
        Math::Vector4f* d = (Math::Vector4f*)Math::Vector4f::DivideXYZ(&neg, pos, cameraPos.w);
        if (pos != d) {
            *pos = *d;
        }
        unk140 = true;
        cameraPos.w = saved;
    }
    return &cameraPos;
}
