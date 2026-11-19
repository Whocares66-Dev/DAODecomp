// Candidate for 0x00803980 GUI::GUIPaperdoll::SetNeckThickness. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x27C / 4];
    float unk27C;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetNeckThickness(float value);
};
}

// FUNCTION: 0x00803980
void GUI::GUIPaperdoll::SetNeckThickness(float value)
{
    SliderWeightFromValue(0x21, &value, false, true);
    unk27C = value;
    QueueMorphUpdate();
}
