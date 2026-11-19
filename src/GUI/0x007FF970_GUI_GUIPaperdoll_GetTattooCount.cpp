// Candidate for 0x007FF970 GUI::GUIPaperdoll::GetTattooCount.

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x2C4];
    int tattooBegin;   // +0x2C4
    int tattooEnd;     // +0x2C8
    int GetTattooCount();
};
}

// FUNCTION: 0x007FF970
int GUI::GUIPaperdoll::GetTattooCount()
{
    int begin = tattooBegin;
    if (begin == 0) {
        return 0;
    }
    return (tattooEnd - begin) >> 5;
}
