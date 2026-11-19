#include <xmmintrin.h>

namespace GraphicsStructures {

class ObjectNodeEmitter {
public:
    int pad0[0x330 / 4];
    unsigned char b330;
    unsigned char flags331;
    unsigned char b332;
    unsigned char b333;
    int pad2;
    int unk338;
    int pad1[(0x470 - 0x33c) / 4];
    __m128 inheritPosition;
    __m128 previousInheritPosition;
    int pad3[4];
    float inheritRotation[4];
    float previousInheritRotationConjugate[4];
    void BuildUpdateContext(void* outContext, const float* v0, const float* v1, const float* v2, const float* v3);
};

}

// FUNCTION: 0x0053EBC0
void GraphicsStructures::ObjectNodeEmitter::BuildUpdateContext(void* outContext, const float* v0, const float* v1, const float* v2, const float* v3)
{
    float* o = (float*)outContext;
    *(__m128*)(o + 4) = *(const __m128*)v1;
    *(__m128*)(o + 12) = *(const __m128*)v3;
    *(__m128*)(o + 8) = *(const __m128*)v2;
    *(__m128*)o = *(const __m128*)v0;
    if (unk338 != 0 && (flags331 & 8) == 0) {
        *((unsigned char*)outContext + 0x40) = 1;
        *(__m128*)((char*)outContext + 0x50) = inheritPosition;
        *(__m128*)((char*)outContext + 0x60) = previousInheritPosition;
        o[0x70 / 4] = inheritRotation[0];
        o[0x74 / 4] = inheritRotation[1];
        o[0x78 / 4] = inheritRotation[2];
        o[0x7c / 4] = inheritRotation[3];
        o[0x80 / 4] = previousInheritRotationConjugate[0];
        o[0x84 / 4] = previousInheritRotationConjugate[1];
        o[0x88 / 4] = previousInheritRotationConjugate[2];
        o[0x8c / 4] = previousInheritRotationConjugate[3];
        return;
    }
    *((unsigned char*)outContext + 0x40) = 0;
}
