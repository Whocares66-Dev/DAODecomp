// Candidate for 0x007FF150 GUI::GUIPaperdoll::GetChinDepth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x244 / 4];
    float unk244;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetChinDepth();
};
}

// FUNCTION: 0x007FF150
float GUI::GUIPaperdoll::GetChinDepth()
{
    return SliderValueFromWeight(0x13, unk244, false, true);
}
