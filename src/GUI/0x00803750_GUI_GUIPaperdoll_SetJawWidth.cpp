// Candidate for 0x00803750 GUI::GUIPaperdoll::SetJawWidth. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x24C / 4];
    float jawWidth;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetJawWidth(float value);
};
}

// FUNCTION: 0x00803750
void GUI::GUIPaperdoll::SetJawWidth(float value)
{
    SliderWeightFromValue(0x15, &value, false, true);
    jawWidth = value;
    QueueMorphUpdate();
}
