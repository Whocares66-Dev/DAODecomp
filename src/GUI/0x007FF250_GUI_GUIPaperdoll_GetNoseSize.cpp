// Candidate for 0x007FF250 GUI::GUIPaperdoll::GetNoseSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x264 / 4];
    float unk264;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetNoseSize();
};
}

// FUNCTION: 0x007FF250
float GUI::GUIPaperdoll::GetNoseSize()
{
    return SliderValueFromWeight(0x1b, unk264, false, true);
}
