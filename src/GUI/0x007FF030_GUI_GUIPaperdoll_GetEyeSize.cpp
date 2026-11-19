// Candidate for 0x007FF030 GUI::GUIPaperdoll::GetEyeSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x210 / 4];
    float eyeWeight;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetEyeSize();
};
}

// FUNCTION: 0x007FF030
float GUI::GUIPaperdoll::GetEyeSize()
{
    return SliderValueFromWeight(6, eyeWeight, false, true);
}
