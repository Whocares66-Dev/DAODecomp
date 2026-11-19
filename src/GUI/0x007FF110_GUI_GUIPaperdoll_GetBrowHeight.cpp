// Candidate for 0x007FF110 GUI::GUIPaperdoll::GetBrowHeight. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x23C / 4];
    float unk23C;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetBrowHeight();
};
}

// FUNCTION: 0x007FF110
float GUI::GUIPaperdoll::GetBrowHeight()
{
    return SliderValueFromWeight(0x11, unk23C, false, true);
}
