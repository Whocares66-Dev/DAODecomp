// Candidate for 0x007FF1B0 GUI::GUIPaperdoll::GetBridgeDepth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x250 / 4];
    float bridgeWeight;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetBridgeDepth();
};
}

// FUNCTION: 0x007FF1B0
float GUI::GUIPaperdoll::GetBridgeDepth()
{
    return SliderValueFromWeight(0x16, bridgeWeight, false, true);
}
