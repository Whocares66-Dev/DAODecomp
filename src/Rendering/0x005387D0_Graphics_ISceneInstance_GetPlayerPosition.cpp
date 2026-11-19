// Candidate for 0x005387D0 Graphics::ISceneInstance::GetPlayerPosition. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <xmmintrin.h>

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x1C];
    __m128 playerPosition;
    void GetPlayerPosition(void* outPosition);
};
}

// FUNCTION: 0x005387D0
void Graphics::ISceneInstance::GetPlayerPosition(void* outPosition)
{
    *(__m128*)outPosition = playerPosition;
}
