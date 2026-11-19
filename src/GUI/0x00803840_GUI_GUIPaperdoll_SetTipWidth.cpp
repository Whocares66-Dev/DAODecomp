// Candidate for 0x00803840 GUI::GUIPaperdoll::SetTipWidth. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x260];
    float tipWidth;
    void SliderWeightFromValue(int id, float *value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetTipWidth(float value);
};
}

// FUNCTION: 0x00803840
void GUI::GUIPaperdoll::SetTipWidth(float value)
{
    SliderWeightFromValue(0x1a, &value, false, true);
    tipWidth = value;
    QueueMorphUpdate();
}
