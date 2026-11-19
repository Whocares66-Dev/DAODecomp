// Candidate for 0x005387B0 Graphics::ISceneInstance::SetPlayerPosition. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    __m128 v;
};
}

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x1C];
    Math::Vector4f playerPosition;
    void SetPlayerPosition(const Math::Vector4f* position);
};
}

// FUNCTION: 0x005387B0
void Graphics::ISceneInstance::SetPlayerPosition(const Math::Vector4f* position)
{
    __m128 tmp = position->v;
    playerPosition.v = tmp;
}
