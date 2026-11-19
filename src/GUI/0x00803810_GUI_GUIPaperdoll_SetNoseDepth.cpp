// Candidate for 0x00803810 GUI::GUIPaperdoll::SetNoseDepth.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x25C / 4];
    float noseDepth;
    void SliderWeightFromValue(int id, float *value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetNoseDepth(float value);
};
}

// FUNCTION: 0x00803810
void GUI::GUIPaperdoll::SetNoseDepth(float value)
{
    SliderWeightFromValue(0x19, &value, false, true);
    noseDepth = value;
    QueueMorphUpdate();
}
