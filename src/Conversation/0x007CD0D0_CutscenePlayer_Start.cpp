// Candidate for 0x007CD0D0 CutscenePlayer::Start.

class CutscenePlayer {
public:
    int pad0[0x94 / 4];
    int state;
    char pad1;
    unsigned char flags;
    char pad2[0x119 - 0x9A];
    bool playedThrough;

    bool Start();
};

// FUNCTION: 0x007CD0D0
bool CutscenePlayer::Start()
{
    flags = flags | 2;
    bool r = (state == 2);
    playedThrough = false;
    return r;
}
