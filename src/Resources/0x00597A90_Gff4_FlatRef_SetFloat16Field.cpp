#include <xmmintrin.h>

namespace Gff4 {

struct FlatRef {
    void* GetFieldPtr(void* field);
    void SetFloat16Field(unsigned int fieldId, float* matrix);
};

}

// FUNCTION: 0x00597A90
void Gff4::FlatRef::SetFloat16Field(unsigned int fieldId, float* matrix) {
    if (fieldId) {
        __m128* p = (__m128*)GetFieldPtr((void*)fieldId);
        const __m128* m = (const __m128*)matrix;
        p[0] = m[0];
        p[1] = m[1];
        p[2] = m[2];
        p[3] = m[3];
    }
}
