#include <xmmintrin.h>
#include <windows.h>
#include "Multithreading/AtomicInt.h"

namespace Endian {
void SwapUInt16(void* p);
}

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

static __forceinline float Dot3(const Vec4f& offset, const __m128& direction, float offsetZ)
{
    return offset.y * direction.m128_f32[1] + offset.x * direction.m128_f32[0] + offsetZ * direction.m128_f32[2];
}

namespace Geometry {
int FootOnSegment(const Vec4f* a, const Vec4f* b, const Vec4f* c, float* outDist2);
}

// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ: candidate is byte-identical (void Exchange(LONG v) { InterlockedExchange(&value, v); }, member LONG volatile value at +0). Score 4 from 1 reference problem: checker wants the import named 'kernel32.dll!InterlockedExchange' in namespace::class::member form; the call is the real Win32 InterlockedExchange (address 0x00ADA1E8 correct). NAME: 0x004EBB40 library ref name 'kernel32.dll!InterlockedExchange' is a DLL import label, not a C++ name; cannot be declared truthfully as a free function. Keeper should decide the import naming convention.

// From src/Core/0x004E9A10_Endian_SwapUInt16.cpp
// FUNCTION: 0x004E9A10
void Endian::SwapUInt16(void* p)
{
    char* b = (char*)p;
    unsigned short v = b[1] & 0xff;
    v |= (b[0] & 0xff) << 8;
    *(unsigned short*)p = v;
}

// From src/Core/0x004EAF10_Geometry_FootOnSegment.cpp
// FUNCTION: 0x004EAF10
int Geometry::FootOnSegment(const Vec4f* a, const Vec4f* b, const Vec4f* c, float* outDist2)
{
    __m128 vb = _mm_load_ps(&b->x);
    __m128 cb = _mm_sub_ps(_mm_load_ps(&c->x), vb);
    __m128 vab = _mm_sub_ps(_mm_load_ps(&a->x), vb);
    Vec4f ab;
    _mm_store_ps(&ab.x, vab);
    float dz = 0.0f;
    float len2 = cb.m128_f32[0] * cb.m128_f32[0] + cb.m128_f32[1] * cb.m128_f32[1] + dz * dz;
    float dot = Dot3(ab, cb, ab.z);
    float t = dot / len2;
    Vec4f pr;
    pr.x = t * cb.m128_f32[0];
    pr.y = t * cb.m128_f32[1];
    pr.z = t * cb.m128_f32[2];
    Vec4f diff;
    _mm_store_ps(&diff.x, _mm_sub_ps(_mm_load_ps(&pr.x), vab));
    float d2 = diff.x * diff.x + diff.y * diff.y + dz * dz;
    *outDist2 = d2;
    if (dot >= 0.0 && dot <= len2) {
        return 1;
    }
    return 0;
}

// From src/Core/0x004EBB40_Multithreading_AtomicInt_Exchange.cpp
// FUNCTION: 0x004EBB40
void Multithreading::AtomicInt::Exchange(LONG v)
{
    InterlockedExchange(&value, v);
}
