// Candidate for 0x007FF0F0 GUI::GUIPaperdoll::GetBrowDepth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x238 / 4];
    float browWeight;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetBrowDepth();
};
}

// FUNCTION: 0x007FF0F0
float GUI::GUIPaperdoll::GetBrowDepth()
{
    return SliderValueFromWeight(0x10, browWeight, false, true);
}
