#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Matrix4x4f {
public:
    Matrix4x4f& operator=(const float* src);
    static Matrix4x4f* Multiply(Matrix4x4f* out, const Matrix4x4f* a, const Matrix4x4f* b);
    float m[16];
};
}

namespace Renderer {
namespace ShadowMaps {
extern Math::Matrix4x4f s_lightViewMatrix;

class Partition {
public:
    void BuildShadowMatrices();

private:
    Math::Matrix4x4f unk00;
    Math::Matrix4x4f projectionView;
    Math::Matrix4x4f textureMatrix;
    int pad1[(0x6a0 - 0xc0) / 4];
    void* shadowTarget;
};
}
}

// FUNCTION: 0x004523B0
void Renderer::ShadowMaps::Partition::BuildShadowMatrices()
{
    Math::Matrix4x4f m;
    Math::Matrix4x4f* p = Math::Matrix4x4f::Multiply(&m, &unk00, &s_lightViewMatrix);
    Math::Matrix4x4f* pv = &projectionView;
    *(__m128*)&pv->m[0] = *(__m128*)&p->m[0];
    *(__m128*)&pv->m[4] = *(__m128*)&p->m[4];
    *(__m128*)&pv->m[8] = *(__m128*)&p->m[8];
    *(__m128*)&pv->m[12] = *(__m128*)&p->m[12];

    float f = (float)*(unsigned int*)((char*)shadowTarget + 0x2c);
    float a = (float)(0.5 / f + 0.5);
    float d[16] = { 0.5f, 0.0f, 0.0f, a, 0.0f, -0.5f, 0.0f, a, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f };

    Math::Matrix4x4f r;
    p = Math::Matrix4x4f::Multiply(&r, &m.operator=(d), pv);
    *(__m128*)&textureMatrix.m[0] = *(__m128*)&p->m[0];
    *(__m128*)&textureMatrix.m[4] = *(__m128*)&p->m[4];
    *(__m128*)&textureMatrix.m[8] = *(__m128*)&p->m[8];
    *(__m128*)&textureMatrix.m[12] = *(__m128*)&p->m[12];
}
