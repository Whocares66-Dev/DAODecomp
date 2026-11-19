// Candidate for 0x00465850 Renderer::ICameraInternal::SetVec120. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <xmmintrin.h>

namespace Renderer {
    class ICameraInternal {
    public:
        void SetVec120(float* color);
        char pad0[0x120];
        __m128 vec120;
    };
}

// FUNCTION: 0x00465850
void Renderer::ICameraInternal::SetVec120(float* color)
{
    __m128 v = _mm_load_ps(color);
    _mm_store_ps((float*)((char*)this + 0x120), v);
}
