// Candidate for 0x00803570 GUI::GUIPaperdoll::SetCheekboneDepth.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x224 / 4];
    float unk224;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetCheekboneDepth(float value);
};
}

// FUNCTION: 0x00803570
void GUI::GUIPaperdoll::SetCheekboneDepth(float value)
{
    SliderWeightFromValue(0xb, &value, false, true);
    unk224 = value;
    QueueMorphUpdate();
}
