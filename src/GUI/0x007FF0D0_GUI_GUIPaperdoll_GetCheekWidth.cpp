// Candidate for 0x007FF0D0 GUI::GUIPaperdoll::GetCheekWidth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x234 / 4];
    float unk234;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetCheekWidth();
};
}

// FUNCTION: 0x007FF0D0
float GUI::GUIPaperdoll::GetCheekWidth()
{
    return SliderValueFromWeight(0xf, unk234, false, true);
}
