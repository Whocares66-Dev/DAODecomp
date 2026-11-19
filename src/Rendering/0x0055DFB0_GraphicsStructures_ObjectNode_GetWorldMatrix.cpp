#include <xmmintrin.h>

namespace GraphicsStructures {
class Object {
public:
    void EnsureTransformsUpdated();
};

class ObjectNode {
public:
    int pad0[0x150 / 4];
    Object* materialInstance;  // at +0x150
    void GetWorldMatrix(float* matrix16);
};
}

// FUNCTION: 0x0055DFB0
void GraphicsStructures::ObjectNode::GetWorldMatrix(float* matrix16)
{
    materialInstance->EnsureTransformsUpdated();
    __m128* src = (__m128*)((char*)this + 0x5c);
    __m128* out = (__m128*)matrix16;
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
    out[3] = src[3];
}
