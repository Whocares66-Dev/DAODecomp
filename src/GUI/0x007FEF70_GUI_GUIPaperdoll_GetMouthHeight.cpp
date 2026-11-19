// Candidate for 0x007FEF70 GUI::GUIPaperdoll::GetMouthHeight. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x1F8 / 4];
    float unk1F8;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetMouthHeight();
};
}

// FUNCTION: 0x007FEF70
float GUI::GUIPaperdoll::GetMouthHeight()
{
    return SliderValueFromWeight(0, unk1F8, false, true);
}
