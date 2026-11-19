// Candidate for 0x006A2D10 CCCreature::TickApproachTimer.

class CCCreatureTimerSource {
public:
    int pad0[2];
    int value;   // +0x8
};

class CCCreature {
public:
    int pad0[0x2B8 / 4];
    CCCreatureTimerSource *timerSource;  // 0x2B8
    int pad1[(0xCEC - 0x2BC) / 4];
    int approachTimer;                   // 0xCEC
    bool approachTimerActive;            // 0xCF0
    void TickApproachTimer();
};

// FUNCTION: 0x006A2D10
void CCCreature::TickApproachTimer()
{
    if (approachTimerActive) {
        approachTimer -= timerSource->value;
    }
}
