// Candidate for 0x007FF170 GUI::GUIPaperdoll::GetChinWidth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x248 / 4];
    float unk248;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetChinWidth();
};
}

// FUNCTION: 0x007FF170
float GUI::GUIPaperdoll::GetChinWidth()
{
    return SliderValueFromWeight(0x14, unk248, false, true);
}
