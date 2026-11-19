// Candidate for 0x007FF210 GUI::GUIPaperdoll::GetNoseDepth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x25C / 4];
    float unk25C;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetNoseDepth();
};
}

// FUNCTION: 0x007FF210
float GUI::GUIPaperdoll::GetNoseDepth()
{
    return SliderValueFromWeight(0x19, unk25C, false, true);
}
