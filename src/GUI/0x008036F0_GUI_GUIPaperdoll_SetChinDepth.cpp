// Candidate for 0x008036F0 GUI::GUIPaperdoll::SetChinDepth.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x244 / 4];
    float chinDepth;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetChinDepth(float value);
};
}

// FUNCTION: 0x008036F0
void GUI::GUIPaperdoll::SetChinDepth(float value)
{
    SliderWeightFromValue(0x13, &value, false, true);
    chinDepth = value;
    QueueMorphUpdate();
}
