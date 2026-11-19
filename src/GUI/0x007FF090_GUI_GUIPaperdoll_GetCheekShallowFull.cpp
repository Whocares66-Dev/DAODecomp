// Candidate for 0x007FF090 GUI::GUIPaperdoll::GetCheekShallowFull. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x22C / 4];
    float unk22C;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetCheekShallowFull();
};
}

// FUNCTION: 0x007FF090
float GUI::GUIPaperdoll::GetCheekShallowFull()
{
    return SliderValueFromWeight(0xd, unk22C, true, true);
}
