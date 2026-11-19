// Candidate for 0x00424030 CGameEffect::SetInvalidWord. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CGameEffect {
public:
    int pad0[0x12];
    int invalid;
    void SetInvalidWord(int param_1);
};

// FUNCTION: 0x00424030
void CGameEffect::SetInvalidWord(int param_1)
{
    invalid = param_1;
}
