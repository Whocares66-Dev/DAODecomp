// Candidate for 0x00803390 GUI::GUIPaperdoll::SetOverbiteUnderbite.

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x204];
    float field_0x204;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetOverbiteUnderbite(float value);
};
}

// FUNCTION: 0x00803390
void GUI::GUIPaperdoll::SetOverbiteUnderbite(float value)
{
    SliderWeightFromValue(3, &value, false, true);
    field_0x204 = value;
    QueueMorphUpdate();
}
