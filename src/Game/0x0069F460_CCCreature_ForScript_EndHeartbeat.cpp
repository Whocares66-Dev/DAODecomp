// Candidate for 0x0069F460 CCCreature::ForScript_EndHeartbeat. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCCreature {
public:
    int pad0[0xC98 / 4];   // 0x000 - 0xC97
    float heartbeatPeriod; // 0xC98
    float heartbeatTimer;  // 0xC9C
    void ForScript_EndHeartbeat();
};

// FUNCTION: 0x0069F460
void CCCreature::ForScript_EndHeartbeat()
{
    heartbeatPeriod = 0.0f;
    heartbeatTimer = 0.0f;
}
