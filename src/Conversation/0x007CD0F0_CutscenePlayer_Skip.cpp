// Candidate for 0x007CD0F0 CutscenePlayer::Skip.

class CutscenePlayer {
public:
    char pad0[8];
    float runTime;
    float clock;
    char pad1[0x94 - 0x10];
    int state;
    char pad2[0x99 - 0x98];
    unsigned char flags;
    char pad3[0x119 - 0x9a];
    bool playedThrough;

    void Skip();
};

// FUNCTION: 0x007CD0F0
void CutscenePlayer::Skip()
{
    float c = clock;
    flags &= 0xfd;
    state = 7;
    if (c >= runTime) {
        playedThrough = true;
    }
}
