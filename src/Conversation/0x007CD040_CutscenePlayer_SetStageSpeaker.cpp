// Candidate for 0x007CD040 CutscenePlayer::SetStageSpeaker. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CutscenePlayer {
public:
    int pad0[0x120 / 4];
    unsigned int stageSpeakerId;
    void SetStageSpeaker(unsigned int speakerId);
};

// FUNCTION: 0x007CD040
void CutscenePlayer::SetStageSpeaker(unsigned int speakerId)
{
    stageSpeakerId = speakerId;
}
