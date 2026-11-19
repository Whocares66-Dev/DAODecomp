#include <xmmintrin.h>

class Math {
public:
    static float __cdecl FastAtan2(float a, float b);
};

// FUNCTION: 0x004CB930
float __cdecl Math::FastAtan2(float a, float b)
{
    float r;
    float off;
    if (a > b) {
        float y;
        _mm_store_ss(&y, _mm_rcp_ss(_mm_load_ss(&a)));
        y = (float)((2.0 - a * y) * y);
        r = -b * y;
        off = 1.5707950592041016f;
    } else {
        float y;
        _mm_store_ss(&y, _mm_rcp_ss(_mm_load_ss(&b)));
        y = (float)((2.0 - b * y) * y);
        r = a * y;
        off = 0.0f;
    }
    float s = r * r;
    float t = (float)(s * 0.0028662257827818394);
    t = (float)(t - 0.016165737062692642);
    t = (float)(t * s);
    t = (float)(t + 0.042909614741802216);
    t = (float)(t * s);
    t = (float)(t - 0.07528963685035706);
    t = (float)(t * s);
    t = (float)(t + 0.10656263679265976);
    t = (float)(t * s);
    t = (float)(t - 0.14208899438381195);
    t = (float)(t * s);
    t = (float)(t + 0.19993551075458527);
    t = (float)(t * s);
    t = (float)(t - 0.33333146572113037);
    t = (float)(t * s);
    t = (float)(t + 1.0);
    t = (float)(r * t);
    return (float)(t + off);
}
