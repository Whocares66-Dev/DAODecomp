// Candidate for 0x00803360 GUI::GUIPaperdoll::SetMouthWidth.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x200 / 4];
    float mouthWidth;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetMouthWidth(float value);
};
}

// FUNCTION: 0x00803360
void GUI::GUIPaperdoll::SetMouthWidth(float value)
{
    SliderWeightFromValue(2, &value, false, true);
    mouthWidth = value;
    QueueMorphUpdate();
}
