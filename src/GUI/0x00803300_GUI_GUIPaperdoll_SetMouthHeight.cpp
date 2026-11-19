// Candidate for 0x00803300 GUI::GUIPaperdoll::SetMouthHeight. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x1F8];
    float mouthHeight;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetMouthHeight(float value);
};
}

// FUNCTION: 0x00803300
void GUI::GUIPaperdoll::SetMouthHeight(float value)
{
    SliderWeightFromValue(0, &value, false, true);
    mouthHeight = value;
    QueueMorphUpdate();
}
