#include <xmmintrin.h>
#include <math.h>

__declspec(align(16)) struct Vec4f { float x, y, z, w; };

class SubActions {
public:
    static int WithinBand(const Vec4f* a, const Vec4f* b, float p3, float p4);
};

// FUNCTION: 0x007A3090
int SubActions::WithinBand(const Vec4f* a, const Vec4f* b, float p3, float p4)
{
    Vec4f d;
    _mm_store_ps((float*)&d, _mm_sub_ps(_mm_load_ps((const float*)b), _mm_load_ps((const float*)a)));
    float zero = 0.0f;
    float sum = d.y * d.y + d.x * d.x + zero * zero;
    volatile float t = (float)sqrt((double)sum);
    float s = t;
    double band = 0.05000000074505806;
    double lo = p4 - band;
    if (lo < 0.0) {
        lo = 0.0;
    }
    int ok = (lo <= s) ? 1 : 0;
    int res = (s <= p3 + band) ? 1 : 0;
    return res & ok;
}
