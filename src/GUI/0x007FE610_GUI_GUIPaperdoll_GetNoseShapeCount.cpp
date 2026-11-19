namespace GUI {
class GUIPaperdoll {
public:
    int GetHeroRaceGenderIndex();
    int GetNoseShapeCount();
};
}

// FUNCTION: 0x007FE610
int GUI::GUIPaperdoll::GetNoseShapeCount()
{
    int iVar1 = GetHeroRaceGenderIndex();
    switch (iVar1) {
    case 0:
    case 2:
    case 3:
    case 5:
        return 6;
    case 1:
        return 4;
    case 4:
        return 5;
    default:
        return 0;
    }
}
