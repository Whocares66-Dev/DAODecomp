#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    int vftableMemoryFootprint;   // +0x0
    char pad0[0xe8 - 4];
    Math::Vector4f faceRotation;  // +0xE8
    char pad1[0x128 - 0xf8];
    float faceTranslation[4];     // +0x128
    void SetFaceFXTransform(const float* rotation4, const float* translation4, int unused);
};
}

// FUNCTION: 0x0055E000
void GraphicsStructures::ObjectNode::SetFaceFXTransform(const float* rotation4, const float* translation4, int unused)
{
    faceRotation.x = rotation4[0];
    faceRotation.y = rotation4[1];
    faceRotation.z = rotation4[2];
    faceRotation.w = rotation4[3];
    *(__m128*)faceTranslation = *(const __m128*)translation4;
}
