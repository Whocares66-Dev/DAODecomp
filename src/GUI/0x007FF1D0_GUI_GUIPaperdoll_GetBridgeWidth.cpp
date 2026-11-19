// Candidate for 0x007FF1D0 GUI::GUIPaperdoll::GetBridgeWidth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x254 / 4];
    float unk254;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetBridgeWidth();
};
}

// FUNCTION: 0x007FF1D0
float GUI::GUIPaperdoll::GetBridgeWidth()
{
    return SliderValueFromWeight(0x17, unk254, false, true);
}
