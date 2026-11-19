// Candidate for 0x005BDD00 EclipsePrivate::CContentRenderer::SetListenerPosition. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.
#include <xmmintrin.h>

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
};
}

namespace EclipsePrivate {
class CContentRenderer {
public:
    int pad0[4];
    Math::Vector4f listenerPosition;
    void SetListenerPosition(const float* position);
};
}

// FUNCTION: 0x005BDD00
void EclipsePrivate::CContentRenderer::SetListenerPosition(const float* position)
{
    __m128 v = _mm_load_ps(position);
    _mm_store_ps((float*)&this->listenerPosition, v);
}
