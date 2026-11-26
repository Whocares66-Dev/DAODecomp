// Candidate for 0x0069D2B0 CCPlayer::ResetPlayTime.

class PlayTimeSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual float GetPlayTime();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0xb4];
    PlayTimeSource* playTimeSource;
};

class CCPlayer {
public:
    char pad0[0x84];
    int playTime;
    int unk88;
    void ResetPlayTime();
};

// FUNCTION: 0x0069D2B0
void CCPlayer::ResetPlayTime()
{
    unk88 = 0;
    EclipseGame* game = EclipseGame::Get();
    playTime = (int)game->playTimeSource->GetPlayTime();
}
