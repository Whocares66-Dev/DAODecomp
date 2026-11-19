// Candidate for 0x00818CA0 Physics::PhysicsManager::SetDebugRenderOrigin. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <xmmintrin.h>

namespace Physics {
class PhysicsManager {
public:
    void SetDebugRenderOrigin(void* vector4);
private:
    int pad0[0x28];
    __m128 debugRenderOrigin;
};
}

// FUNCTION: 0x00818CA0
void Physics::PhysicsManager::SetDebugRenderOrigin(void* vector4) {
    debugRenderOrigin = *(__m128*)vector4;
}
