// Candidate for 0x00537B80 GraphicsStructures::SceneCamera::SetVec120. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <xmmintrin.h>

namespace Math {
    struct __declspec(align(16)) Vector4f {
        float x, y, z, w;
    };
}

namespace GraphicsStructures {
    struct SceneCamera_data_t {
        char pad0[0x30];
        Math::Vector4f vec120;
    };

    class SceneCamera {
    public:
        void SetVec120(const Math::Vector4f* value);
        char pad0[0x30];
        Math::Vector4f vec120;
    };
}

// FUNCTION: 0x00537B80
void GraphicsStructures::SceneCamera::SetVec120(const Math::Vector4f* value) {
    __m128 v = _mm_load_ps(&value->x);
    _mm_store_ps(&this->vec120.x, v);
}
