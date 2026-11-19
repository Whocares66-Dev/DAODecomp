// Candidate for 0x0062EB90 CCParty::ForceReplan. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCParty {
public:
    int pad0[0x224 / 4];
    float followAccumulator;
    static float s_replanSeconds;
    void ForceReplan();
};

// FUNCTION: 0x0062EB90
void CCParty::ForceReplan()
{
    this->followAccumulator = s_replanSeconds;
}
