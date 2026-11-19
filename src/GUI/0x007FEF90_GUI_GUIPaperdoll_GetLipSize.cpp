// Candidate for 0x007FEF90 GUI::GUIPaperdoll::GetLipSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x1FC / 4];
    float unk1FC;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetLipSize();
};
}

// FUNCTION: 0x007FEF90
float GUI::GUIPaperdoll::GetLipSize()
{
    return SliderValueFromWeight(1, unk1FC, false, true);
}
