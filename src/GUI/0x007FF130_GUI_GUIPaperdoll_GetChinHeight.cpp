// Candidate for 0x007FF130 GUI::GUIPaperdoll::GetChinHeight. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x240 / 4];
    float unk240;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetChinHeight();
};
}

// FUNCTION: 0x007FF130
float GUI::GUIPaperdoll::GetChinHeight()
{
    return SliderValueFromWeight(0x12, unk240, false, true);
}
