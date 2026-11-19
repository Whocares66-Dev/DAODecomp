// Candidate for 0x008033F0 GUI::GUIPaperdoll::SetEyeHeight.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x20C / 4];
    float eyeHeight;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetEyeHeight(float value);
};
}

// FUNCTION: 0x008033F0
void GUI::GUIPaperdoll::SetEyeHeight(float value)
{
    SliderWeightFromValue(5, &value, false, true);
    eyeHeight = value;
    QueueMorphUpdate();
}
