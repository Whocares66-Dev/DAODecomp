class CCCreature {
public:
    int GetRacialType();
    unsigned char GetGender();
};

namespace GUI {
class GUIPaperdoll {
public:
    static int GetRaceGenderIndex(CCCreature* creature);
};
}

// FUNCTION: 0x007FDCA0
int GUI::GUIPaperdoll::GetRaceGenderIndex(CCCreature* creature)
{
    switch (creature->GetRacialType()) {
    case 1:
        return (creature->GetGender() != 1) + 2;
    case 2:
        return (creature->GetGender() != 1) + 4;
    default:
        return creature->GetGender() != 1;
    }
}
