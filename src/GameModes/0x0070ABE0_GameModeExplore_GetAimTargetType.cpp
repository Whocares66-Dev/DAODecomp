// Candidate for 0x0070ABE0 GameModeExplore::GetAimTargetType. Check: python tools/daocheck.py <this file>

// keeps its own GameModeExplore: C2065 'unk40' : undeclared identifier
class GameModeExplore {
public:
    int GetAimTargetType();
    int pad0[16];
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
};

// FUNCTION: 0x0070ABE0
int GameModeExplore::GetAimTargetType()
{
    if (unk40 != 0) {
        return unk4C;
    }
    return unk54;
}
