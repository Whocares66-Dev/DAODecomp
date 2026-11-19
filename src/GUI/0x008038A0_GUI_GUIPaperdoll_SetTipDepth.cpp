// Candidate for 0x008038A0 GUI::GUIPaperdoll::SetTipDepth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x268 / 4];
    float tipDepth;
    void SliderWeightFromValue(int id, float *value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetTipDepth(float value);
};
}

// FUNCTION: 0x008038A0
void GUI::GUIPaperdoll::SetTipDepth(float value)
{
    SliderWeightFromValue(0x1c, &value, false, true);
    tipDepth = value;
    QueueMorphUpdate();
}
