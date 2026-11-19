// Candidate for 0x007FF190 GUI::GUIPaperdoll::GetJawWidth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x24C / 4];
    float unk24C;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetJawWidth();
};
}

// FUNCTION: 0x007FF190
float GUI::GUIPaperdoll::GetJawWidth()
{
    return SliderValueFromWeight(0x15, unk24C, false, true);
}
