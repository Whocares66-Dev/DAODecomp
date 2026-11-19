// Candidate for 0x00803660 GUI::GUIPaperdoll::SetBrowDepth. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x238 / 4];
    float unk238;
    void SliderWeightFromValue(int id, float *value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetBrowDepth(float value);
};
}

// FUNCTION: 0x00803660
void GUI::GUIPaperdoll::SetBrowDepth(float value)
{
    SliderWeightFromValue(0x10, &value, false, true);
    unk238 = value;
    QueueMorphUpdate();
}
