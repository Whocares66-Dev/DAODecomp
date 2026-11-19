#include <xmmintrin.h>

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
};
}

namespace EclipsePrivate {
class CContentRenderer {
public:
    int pad0[8];
    Math::Vector4f listenerForward;
    Math::Vector4f listenerUp;
    void SetListenerOrientation(const float* forward, const float* up);
};
}

// FUNCTION: 0x005BDD20
void EclipsePrivate::CContentRenderer::SetListenerOrientation(const float* forward, const float* up)
{
    *(__m128*)&this->listenerUp = *(const __m128*)up;
    *(__m128*)&this->listenerForward = *(const __m128*)forward;
}
