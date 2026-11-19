// Candidate for 0x007CD010 CutscenePlayer::SetBlockingLoad.

class CutscenePlayer {
public:
    char pad0[0x99];
    unsigned char unk99;

    void SetBlockingLoad(unsigned char value);
};

// FUNCTION: 0x007CD010
void CutscenePlayer::SetBlockingLoad(unsigned char value)
{
    if (value != 0) {
        unk99 &= 1;
        return;
    }
    unk99 &= 0xfe;
}
