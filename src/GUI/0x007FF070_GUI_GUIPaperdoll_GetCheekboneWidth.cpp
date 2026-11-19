// Candidate for 0x007FF070 GUI::GUIPaperdoll::GetCheekboneWidth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x228 / 4];
    float unk228;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetCheekboneWidth();
};
}

// FUNCTION: 0x007FF070
float GUI::GUIPaperdoll::GetCheekboneWidth()
{
    return SliderValueFromWeight(0xc, unk228, false, true);
}
