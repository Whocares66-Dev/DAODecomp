// Candidate for 0x00565A30 GraphicsStructures::ExportValue::ExportValue. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <xmmintrin.h>

namespace GraphicsStructures {
class ExportValue {
public:
    __m128 row;
    float* target;          // +0x10
    int pad1[5];
    unsigned int valueType; // +0x28
    int pad2;
    void Init(void* source);
};
}

// FUNCTION: 0x00565A30
void GraphicsStructures::ExportValue::Init(void* source)
{
    target = (float*)source;
    row = *(const __m128*)source;
}
