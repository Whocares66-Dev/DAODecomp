#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include "AreaEntry.h"  // verified class header (tools/adopt.py)
// AreaEntry keeps its verified string storage; give the VC8 library type a distinct name.
#define wstring vc8_wstring
#define vector vc8_vector
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef vector
#undef wstring

class __declspec(align(16)) Vector3 {
public:
    float x, y, z, w;
    void* CopyXYZ(void* src);
};



namespace std {
template<class T>
struct vector {
    T* first;
    T* last;
    T* end;
    int Count() const { return first == 0 ? 0 : (int)(last - first); }
    static char s_default[0x50];
};
}

class CCArea {
public:
    char pad0[0x6A4];
    std::vector<AreaEntry> entries;

    void* FindNearestNamedEntry(void* name, float* position);
};

// FUNCTION: 0x0067CDD0
void* CCArea::FindNearestNamedEntry(void* name, float* position)
{
    static char s_noEntry[0x50];
    float bestDist = FLT_MAX;
    int bestIdx = -1;
    unsigned i = 0;
    void* nm = name;
    float* pos = position;
    float sq = 0.0f;
    unsigned off = 0;
    for (;;) {
        if (!(i < (unsigned)entries.Count()))
            break;
        char* src = (i < (unsigned)entries.Count()) ? (char*)entries.first + off : std::vector<AreaEntry>::s_default;
        ECBase::ECString* s = (ECBase::ECString*)(src + 0x18);
        if (*s == *(const ECBase::ECString*)nm) {
            Vector3 v;
            v.CopyXYZ(src);
            Vector3 d;
            _mm_store_ps((float*)&d, _mm_sub_ps(_mm_load_ps((float*)&v), _mm_load_ps(pos)));
            float zero = 0.0f;
            sq = d.x * d.x + d.y * d.y + zero * zero;
            float dist = sqrtf(sq);
            if (dist < bestDist) {
                bestIdx = (int)i;
                bestDist = dist;
            }
        }
        i++;
        off += 0x50;
    }
    if ((unsigned)bestIdx < (unsigned)entries.Count()) {
        return ((unsigned)bestIdx < (unsigned)entries.Count()) ? (char*)entries.first + bestIdx * 0x50 : std::vector<AreaEntry>::s_default;
    }
    return s_noEntry;
}
