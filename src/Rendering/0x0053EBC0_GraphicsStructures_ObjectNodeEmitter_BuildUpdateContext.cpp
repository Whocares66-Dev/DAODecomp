#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"

// FUNCTION: 0x0053EBC0
void GraphicsStructures::ObjectNodeEmitter::BuildUpdateContext(void* outContext, const float* v0, const float* v1, const float* v2, const float* v3)
{
    float* o = (float*)outContext;
    *(__m128*)(o + 4) = *(const __m128*)v1;
    *(__m128*)(o + 12) = *(const __m128*)v3;
    *(__m128*)(o + 8) = *(const __m128*)v2;
    *(__m128*)o = *(const __m128*)v0;
    if (params.unk08 != 0 && (params.flags1 & 8) == 0) {
        *((unsigned char*)outContext + 0x40) = 1;
        *(__m128*)((char*)outContext + 0x50) = inheritPosition.v;
        *(__m128*)((char*)outContext + 0x60) = previousInheritPosition.v;
        o[0x70 / 4] = inheritRotation.x;
        o[0x74 / 4] = inheritRotation.y;
        o[0x78 / 4] = inheritRotation.z;
        o[0x7c / 4] = inheritRotation.w;
        o[0x80 / 4] = previousInheritRotationConjugate.x;
        o[0x84 / 4] = previousInheritRotationConjugate.y;
        o[0x88 / 4] = previousInheritRotationConjugate.z;
        o[0x8c / 4] = previousInheritRotationConjugate.w;
        return;
    }
    *((unsigned char*)outContext + 0x40) = 0;
}
