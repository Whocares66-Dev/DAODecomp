// Candidate for 0x007FF270 GUI::GUIPaperdoll::GetTipDepth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x268 / 4];
    float tipWeight;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetTipDepth();
};
}

// FUNCTION: 0x007FF270
float GUI::GUIPaperdoll::GetTipDepth()
{
    return SliderValueFromWeight(0x1c, tipWeight, false, true);
}
