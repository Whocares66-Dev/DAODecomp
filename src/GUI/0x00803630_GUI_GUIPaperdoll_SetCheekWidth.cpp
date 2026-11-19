// Candidate for 0x00803630 GUI::GUIPaperdoll::SetCheekWidth. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x234 / 4];
    float unk234;
    void SliderWeightFromValue(int id, float *value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetCheekWidth(float value);
};
}

// FUNCTION: 0x00803630
void GUI::GUIPaperdoll::SetCheekWidth(float value)
{
    SliderWeightFromValue(0xf, &value, false, true);
    unk234 = value;
    QueueMorphUpdate();
}
