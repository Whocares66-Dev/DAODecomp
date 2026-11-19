// Candidate for 0x007FF230 GUI::GUIPaperdoll::GetTipWidth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x260 / 4];
    float field260;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetTipWidth();
};
}

// FUNCTION: 0x007FF230
float GUI::GUIPaperdoll::GetTipWidth()
{
    return SliderValueFromWeight(0x1a, field260, false, true);
}
