// Candidate for 0x00803920 GUI::GUIPaperdoll::SetEarHeight.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x274 / 4];
    float earHeight;
    void SliderWeightFromValue(int id, float *value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetEarHeight(float value);
};
}

// FUNCTION: 0x00803920
void GUI::GUIPaperdoll::SetEarHeight(float value)
{
    SliderWeightFromValue(0x1f, &value, false, true);
    earHeight = value;
    QueueMorphUpdate();
}
