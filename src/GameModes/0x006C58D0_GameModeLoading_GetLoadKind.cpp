// Candidate for 0x006C58D0 GameModeLoading::GetLoadKind. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GameModeLoading {
public:
    int pad0[0x84 / 4];
    unsigned short loadKind;
    unsigned short GetLoadKind();
};

// FUNCTION: 0x006C58D0
unsigned short GameModeLoading::GetLoadKind()
{
    return loadKind;
}
