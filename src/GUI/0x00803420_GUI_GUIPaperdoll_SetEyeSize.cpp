// Candidate for 0x00803420 GUI::GUIPaperdoll::SetEyeSize.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x210 / 4];
    float eyeSize;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetEyeSize(float value);
};
}

// FUNCTION: 0x00803420
void GUI::GUIPaperdoll::SetEyeSize(float value)
{
    SliderWeightFromValue(6, &value, false, true);
    eyeSize = value;
    QueueMorphUpdate();
}
