// Candidate for 0x008037E0 GUI::GUIPaperdoll::SetNoseHeight. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x258 / 4];
    float unk258;
    void SliderWeightFromValue(int id, float *value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetNoseHeight(float value);
};
}

// FUNCTION: 0x008037E0
void GUI::GUIPaperdoll::SetNoseHeight(float value)
{
    SliderWeightFromValue(0x18, &value, false, true);
    unk258 = value;
    QueueMorphUpdate();
}
