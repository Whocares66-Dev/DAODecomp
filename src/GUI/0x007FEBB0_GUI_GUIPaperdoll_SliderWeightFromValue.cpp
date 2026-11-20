namespace GUI {
class GUIPaperdoll {
public:
    void GetMorphSliderScales(int id, float* lo, float* hi);
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
};
}

// FUNCTION: 0x007FEBB0
void GUI::GUIPaperdoll::SliderWeightFromValue(int id, float* value, bool invert, bool isSigned)
{
    float hi;
    GetMorphSliderScales(id, (float*)&id, &hi);
    float lo = *(float*)&id;
    if (isSigned) {
        if (*value < 0.0f) {
            *value = lo * *value;
            if (invert) *value = lo - *value;
        } else {
            *value = hi * *value;
            if (invert) *value = hi - *value;
        }
        return;
    }
    if (invert) {
        *value = hi - (*value + 1.0) * 0.5 * (lo + hi);
        return;
    }
    *value = (*value + 1.0) * 0.5 * (lo + hi) - lo;
}
