// Candidate for 0x008033C0 GUI::GUIPaperdoll::SetEyeSpacing.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x208 / 4];
    float eyeSpacing;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetEyeSpacing(float value);
};
}

// FUNCTION: 0x008033C0
void GUI::GUIPaperdoll::SetEyeSpacing(float value)
{
    SliderWeightFromValue(4, &value, false, true);
    eyeSpacing = value;
    QueueMorphUpdate();
}
