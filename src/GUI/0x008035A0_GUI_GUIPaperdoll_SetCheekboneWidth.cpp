// Candidate for 0x008035A0 GUI::GUIPaperdoll::SetCheekboneWidth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x228];
    float cheekboneWidth;
    void SliderWeightFromValue(int id, float *value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetCheekboneWidth(float value);
};
}

// FUNCTION: 0x008035A0
void GUI::GUIPaperdoll::SetCheekboneWidth(float value)
{
    SliderWeightFromValue(0xc, &value, false, true);
    cheekboneWidth = value;
    QueueMorphUpdate();
}
