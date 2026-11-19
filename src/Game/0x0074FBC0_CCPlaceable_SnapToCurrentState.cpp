// Candidate for 0x0074FBC0 CCPlaceable::SnapToCurrentState. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCPlaceable {
public:
    int pad0[0x658 / 4];
    unsigned short state;
    void ForScript_SetPlaceableState(int stateValue, int flag);
    void SnapToCurrentState();
};

// FUNCTION: 0x0074FBC0
void CCPlaceable::SnapToCurrentState()
{
    ForScript_SetPlaceableState(state, 1);
}
