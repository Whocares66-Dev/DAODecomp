// Candidate for 0x007CD290 CutscenePlayer::IsFinished.

class CutscenePlayer {
public:
    char pad0[0x18];
    bool ended;
    char pad1[0x94 - 0x19];
    int state;
    char pad2[0xe8 - 0x98];
    int speakingLines;
    char pad3[0x11c - 0xec];
    bool playUntilVoCompletes;

    bool IsFinished();
};

// FUNCTION: 0x007CD290
bool CutscenePlayer::IsFinished()
{
    if (state == 6) {
        return true;
    }
    if (playUntilVoCompletes) {
        return ended && speakingLines == 0;
    }
    return ended;
}
