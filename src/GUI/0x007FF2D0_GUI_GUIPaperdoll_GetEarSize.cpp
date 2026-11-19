// Candidate for 0x007FF2D0 GUI::GUIPaperdoll::GetEarSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x278 / 4];
    float unk278;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetEarSize();
};
}

// FUNCTION: 0x007FF2D0
float GUI::GUIPaperdoll::GetEarSize()
{
    return SliderValueFromWeight(0x20, unk278, false, false);
}
