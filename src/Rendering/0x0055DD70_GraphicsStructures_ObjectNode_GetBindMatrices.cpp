#include <xmmintrin.h>

namespace Stub {
class Blueprint {
public:
    void* GetAddress_0x40();
    void* GetAddress_0x80();
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint;

class ObjectNode {
public:
    int pad0[0x174 / 4];
    Stub::Blueprint* blueprint;  // at +0x174
    void GetBindMatrices(float* bind16, float* inverseBind16);
};
}

// FUNCTION: 0x0055DD70
void GraphicsStructures::ObjectNode::GetBindMatrices(float* bind16, float* inverseBind16)
{
    __m128* src = (__m128*)blueprint->GetAddress_0x40();
    __m128* dst = (__m128*)bind16;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    src = (__m128*)blueprint->GetAddress_0x80();
    dst = (__m128*)inverseBind16;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}
