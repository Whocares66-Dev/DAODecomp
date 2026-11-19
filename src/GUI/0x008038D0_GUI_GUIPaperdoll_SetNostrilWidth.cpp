// Candidate for 0x008038D0 GUI::GUIPaperdoll::SetNostrilWidth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    char pad0[0x26C];
    float unk26C;
    void SetNostrilWidth(float value);
};
}

// FUNCTION: 0x008038D0
void GUI::GUIPaperdoll::SetNostrilWidth(float value)
{
    SliderWeightFromValue(0x1d, &value, false, true);
    unk26C = value;
    QueueMorphUpdate();
}
