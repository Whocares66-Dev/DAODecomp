#include <xmmintrin.h>

namespace Gff4 {

struct FlatRef {
    void* GetFieldPtr(void* field);
    void SetVector4Field(void* field, const float* v);
};

}

// FUNCTION: 0x00569170
void Gff4::FlatRef::SetVector4Field(void* field, const float* v) {
    if (field) {
        __m128* p = (__m128*)GetFieldPtr(field);
        *p = *(const __m128*)v;
    }
}
