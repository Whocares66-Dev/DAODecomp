// Candidate for 0x007FEFF0 GUI::GUIPaperdoll::GetEyeSpacing. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x208 / 4];
    float unk208;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetEyeSpacing();
};
}

// FUNCTION: 0x007FEFF0
float GUI::GUIPaperdoll::GetEyeSpacing()
{
    return SliderValueFromWeight(4, unk208, false, true);
}
