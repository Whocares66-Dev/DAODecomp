// Candidate for 0x007FEFB0 GUI::GUIPaperdoll::GetMouthWidth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x200 / 4];
    float mouthWeight;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetMouthWidth();
};
}

// FUNCTION: 0x007FEFB0
float GUI::GUIPaperdoll::GetMouthWidth()
{
    return SliderValueFromWeight(2, mouthWeight, false, true);
}
