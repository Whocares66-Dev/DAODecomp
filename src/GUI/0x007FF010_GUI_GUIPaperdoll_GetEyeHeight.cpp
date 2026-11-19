// Candidate for 0x007FF010 GUI::GUIPaperdoll::GetEyeHeight. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x20C / 4];
    float unk20C;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetEyeHeight();
};
}

// FUNCTION: 0x007FF010
float GUI::GUIPaperdoll::GetEyeHeight()
{
    return SliderValueFromWeight(5, unk20C, false, true);
}
