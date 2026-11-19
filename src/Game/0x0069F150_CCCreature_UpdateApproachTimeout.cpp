// Candidate for 0x0069F150 CCCreature::UpdateApproachTimeout. Check: python tools/daocheck.py <this file>

class CCCreature {
public:
    int pad0[0xCEC / 4];       // 0x000 - 0x0EB
    int approachTimer;         // 0xCEC
    bool approachTimerActive;  // 0xCF0
    bool UpdateApproachTimeout();
};

// FUNCTION: 0x0069F150
bool CCCreature::UpdateApproachTimeout()
{
    bool active = approachTimer > 0;
    approachTimerActive = active;
    return !active;
}
