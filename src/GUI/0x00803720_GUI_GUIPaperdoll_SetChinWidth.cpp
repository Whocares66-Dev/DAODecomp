// Candidate for 0x00803720 GUI::GUIPaperdoll::SetChinWidth.

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x248];
    float chinWidth;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetChinWidth(float value);
};
}

// FUNCTION: 0x00803720
void GUI::GUIPaperdoll::SetChinWidth(float value)
{
    SliderWeightFromValue(0x14, &value, false, true);
    chinWidth = value;
    QueueMorphUpdate();
}
