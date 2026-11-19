// Candidate for 0x008035D0 GUI::GUIPaperdoll::SetCheekShallowFull. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x22C];
    float field_0x22C;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetCheekShallowFull(float value);
};
}

// FUNCTION: 0x008035D0
void GUI::GUIPaperdoll::SetCheekShallowFull(float value)
{
    SliderWeightFromValue(0xd, &value, true, true);
    field_0x22C = value;
    QueueMorphUpdate();
}
