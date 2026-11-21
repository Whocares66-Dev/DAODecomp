#include <windows.h>

namespace GUI { class GUIPaperdoll {
public:
    static float s_morphWeightThreshold;
    void GetMorphSliderScales(int id, float* lo, float* hi);
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
}; }



// FUNCTION: 0x007FE9E0
float GUI::GUIPaperdoll::SliderValueFromWeight(int id, float weight, bool invert, bool isSigned)
{
    float hi;
    GetMorphSliderScales(id, (float*)&id, &hi);
    float lo = *(float*)&id;
    if (isSigned) {
        if (weight < -0.001f) {
            if (invert) weight = lo - weight;
            return (float)(weight / lo < -1.0 ? -1.0 : weight / lo);
        }
        if (weight > s_morphWeightThreshold) {
            if (invert) weight = hi - weight;
            return (float)(weight / hi > 1.0 ? 1.0 : weight / hi);
        }
        { return invert ? 1.0f : 0.0f; }

    }
    if (lo + hi < 0.0010000000474974513) { return invert ? 1.0f : 0.0f; }
    double q = (weight + lo) / (lo + hi);
    float v = invert ? 1.0 - (q + q) : (q + q) - 1.0;
    float c = -1.0 > v ? -1.0f : v; float r; if (1.0 < c) r = 1.0f; else r = -1.0 > v ? -1.0f : v; return r;
}







