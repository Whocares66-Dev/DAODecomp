// Candidate for 0x007500D0 CCPlaceable::RestoreState. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCPlaceable {
public:
    int pad0[0x5EC / 4];
    int trapDetected;
    void ForScript_SetTrapDetected(int a, int b);
    void RestoreState();
};

// FUNCTION: 0x007500D0
void CCPlaceable::RestoreState()
{
    ForScript_SetTrapDetected(trapDetected, 1);
}
