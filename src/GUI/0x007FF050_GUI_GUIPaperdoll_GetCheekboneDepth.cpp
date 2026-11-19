// Candidate for 0x007FF050 GUI::GUIPaperdoll::GetCheekboneDepth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x224 / 4];
    float cheekboneWeight;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetCheekboneDepth();
};
}

// FUNCTION: 0x007FF050
float GUI::GUIPaperdoll::GetCheekboneDepth()
{
    return SliderValueFromWeight(0xb, cheekboneWeight, false, true);
}
