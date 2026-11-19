// Candidate for 0x00632BB0 CCParty::GetFollowerFormationPositionForControlled.

class CClientExoApp {
public:
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    int pad0[0x224 / 4];
    float followAccumulator;
    float sideFlipTimer;
    int pad1[0x224 / 4];
    unsigned char formationSide;
    void GetFollowerWouldBeLocation(float* a, int id, unsigned int b);
    void GetFollowerFormationPositionForControlled(float* a, unsigned int b);
};

// FUNCTION: 0x00632BB0
void CCParty::GetFollowerFormationPositionForControlled(float* a, unsigned int b)
{
    int id;
    if (g_clientExoApp == 0) {
        id = -1;
    } else {
        id = g_clientExoApp->GetControlledCreatureId();
    }
    this->GetFollowerWouldBeLocation(a, id, b);
}
