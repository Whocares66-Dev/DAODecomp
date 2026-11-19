// Candidate for 0x007FF1F0 GUI::GUIPaperdoll::GetNoseHeight. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x258 / 4];
    float unk258;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetNoseHeight();
};
}

// FUNCTION: 0x007FF1F0
float GUI::GUIPaperdoll::GetNoseHeight()
{
    return SliderValueFromWeight(0x18, unk258, false, true);
}
