// Candidate for 0x00803600 GUI::GUIPaperdoll::SetCheekboneHeight.

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x230];
    float cheekboneHeight;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetCheekboneHeight(float value);
};
}

// FUNCTION: 0x00803600
void GUI::GUIPaperdoll::SetCheekboneHeight(float value)
{
    SliderWeightFromValue(0xe, &value, false, true);
    cheekboneHeight = value;
    QueueMorphUpdate();
}
