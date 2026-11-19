// Candidate for 0x007FEFD0 GUI::GUIPaperdoll::GetOverbiteUnderbite. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x204 / 4];
    float unk204;
    float GetOverbiteUnderbite();
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
};
}

// FUNCTION: 0x007FEFD0
float GUI::GUIPaperdoll::GetOverbiteUnderbite()
{
    return SliderValueFromWeight(3, unk204, false, true);
}
