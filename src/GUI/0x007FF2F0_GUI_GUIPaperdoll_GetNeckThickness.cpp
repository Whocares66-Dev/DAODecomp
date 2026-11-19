// Candidate for 0x007FF2F0 GUI::GUIPaperdoll::GetNeckThickness. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x27C / 4];
    float unk27C;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetNeckThickness();
};
}

// FUNCTION: 0x007FF2F0
float GUI::GUIPaperdoll::GetNeckThickness()
{
    return SliderValueFromWeight(0x21, unk27C, false, true);
}
