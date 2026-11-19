// Candidate for 0x007FF290 GUI::GUIPaperdoll::GetNostrilWidth. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x26C / 4];
    float unk26C;
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
    float GetNostrilWidth();
};
}

// FUNCTION: 0x007FF290
float GUI::GUIPaperdoll::GetNostrilWidth()
{
    return SliderValueFromWeight(0x1d, unk26C, false, true);
}
