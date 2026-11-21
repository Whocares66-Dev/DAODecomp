
// best attempt, score 2 (0 = match), Claude Opus (subscription): Score 2 (was 101): only row 0's xmm1/xmm2 roles swapped at +0x34/+0x3c (mine: movaps xmm1,[esi]; movaps xmm2,xmm0; mulps xmm1,xmm2). Keys found: separate Vector4f p (union __m128/xyzw) for the products (shares t's stack slot), row loads via _mm_load_ps (keeps each row load after the previous fstp; plain *(__m128*) loads get hoisted), sums p.x+p.y+p.z+p.w, row 0 t loaded with _mm_load_ps(&t.x) (gives the tv copy), rows 1-2 use t.v. Row-0 register choice depends on rows 1-2: all three _mm_load_ps(&t.x) (or a __forceinline Dot4(const float*,const float*) for all rows) makes row 0 exact but row 1 gets an extra movaps xmm2,xmm0 (175 bytes). Tried: operand swaps (no effect), named r0 local, named tv local (loses the copy), plain row loads, _mm_store_ps for row 1, row1/row2 mixes. Next: find what makes row 1 reuse xmm0 in the all-intrinsic version (e.g. a Dot helper taking Vector4f by value or const ref, distinct p per row, or t declared as __m128 member access in another form).
#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    union {
        __m128 v;
        struct { float x, y, z, w; };
    };
};

class __declspec(align(16)) Matrix4x4f {
public:
    void Transpose(float* out);
    float* InverseRigid(float* out);
    Vector4f row0;
    Vector4f row1;
    Vector4f row2;
    Vector4f row3;
};
}

static __forceinline float Dot(const Math::Vector4f& a, const Math::Vector4f& b)
{
    Math::Vector4f p;
    p.v = _mm_mul_ps(a.v, b.v);
    return p.x + p.y + p.z + p.w;
}

// FUNCTION: 0x004D3830
float* Math::Matrix4x4f::InverseRigid(float* out)
{
    Vector4f t;
    t.x = -row0.w;
    t.y = -row1.w;
    t.z = -row2.w;
    t.w = 1.0f;
    Transpose(out);
    Matrix4x4f* m = (Matrix4x4f*)out;
    Vector4f p;
    p.v = _mm_mul_ps(_mm_load_ps(&t.x), _mm_load_ps(out));
    out[3] = p.x + p.y + p.z + p.w;
    p.v = _mm_mul_ps(*(const __m128*)&t.x, _mm_load_ps(out + 4));
    out[7] = p.x + p.y + p.z + p.w;
    p.v = _mm_mul_ps(_mm_load_ps(&t.x), _mm_load_ps(out + 8));
    out[11] = p.x + p.y + p.z + p.w;
    m->row3.x = 0.0f;
    m->row3.y = 0.0f;
    m->row3.z = 0.0f;
    return out;
}

