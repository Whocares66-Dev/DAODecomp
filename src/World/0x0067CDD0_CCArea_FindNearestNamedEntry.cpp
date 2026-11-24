#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include "AreaEntry.h"
#include "ECBase/ECDynArray.h"

class __declspec(align(16)) Vector3 {
public:
    float x, y, z, w;
    void* CopyXYZ(void* src);
};




class CCArea {
public:
    char pad0[0x6A0];
    ECBase::ECDynArray<AreaEntry> entries;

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
        if (!(i < entries.size()))
            break;
        char* src = (char*)entries.GetOrDefault(i);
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
    if ((unsigned)bestIdx < entries.size()) {
        return entries.GetOrDefault(bestIdx);
    }
    return s_noEntry;
}
