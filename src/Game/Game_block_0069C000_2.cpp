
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

class SoundEmitter {
public:
    void StopAllInstances();
    int pad[0x60 / 4];
};

class CCCreature {
public:
    int pad0[0x870 / 4];
    SoundEmitter soundEmitter;   // 0x870
    SoundEmitter soundEmitter2;  // 0x8D0
    void StopAllSounds();
};

class Effects {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void ApplyAllEffects(int);
    virtual void RemoveAllEffects();
};

class CCItem {
public:
    int pad0[0x70 / 4];
    Effects effects;
    static void ApplyAllEffectsCallback(void* item);
};

// From src/Game/0x0069D2B0_CCPlayer_ResetPlayTime.cpp
// FUNCTION: 0x0069D2B0
void CCPlayer::ResetPlayTime()
{
    unk88 = 0;
    EclipseGame* game = EclipseGame::Get();
    playTime = (int)game->playTimeSource->GetPlayTime();
}

// From src/Game/0x0069E590_CCCreature_StopAllSounds.cpp
// FUNCTION: 0x0069E590
void CCCreature::StopAllSounds()
{
    soundEmitter.StopAllInstances();
    soundEmitter2.StopAllInstances();
}

// From src/Game/0x0069EC50_CCItem_ApplyAllEffectsCallback.cpp
// FUNCTION: 0x0069EC50
void CCItem::ApplyAllEffectsCallback(void* item)
{
    ((CCItem*)item)->effects.ApplyAllEffects(0);
}
