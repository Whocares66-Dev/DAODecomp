// Candidate for 0x007FF0B0 GUI::GUIPaperdoll::GetCheekboneHeight. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x230 / 4];
    float unk230;
    float GetCheekboneHeight();
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);
};
}

// FUNCTION: 0x007FF0B0
float GUI::GUIPaperdoll::GetCheekboneHeight()
{
    return SliderValueFromWeight(0xe, unk230, false, true);
}
