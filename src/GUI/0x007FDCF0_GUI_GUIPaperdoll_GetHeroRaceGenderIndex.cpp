// Candidate for 0x007FDCF0 GUI::GUIPaperdoll::GetHeroRaceGenderIndex. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x58 / 4];
    void* unk58;
    static int GetRaceGenderIndex(void* creature);
    int GetHeroRaceGenderIndex();
};
}

// FUNCTION: 0x007FDCF0
int GUI::GUIPaperdoll::GetHeroRaceGenderIndex()
{
    return GetRaceGenderIndex(unk58);
}
