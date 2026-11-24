#include "ECBase/ECDynArray.h"

// Candidate for 0x007661B0 GameModePartyPicker::DeselectEntry.

class CCCreature {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0A(); virtual void s0B();
    virtual void s0C(); virtual void s0D(); virtual void s0E(); virtual void s0F();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s1A(); virtual void s1B();
    virtual void s1C(); virtual void s1D(); virtual void s1E(); virtual void s1F();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s2A(); virtual void s2B();
    virtual void vfB0(int a, float b, float c, int d);
    void PlaySoundSet(int id, float volume, int flag);
};

class EclipseClock {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04();
    virtual double vf14();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0xb4];
    EclipseClock* unkB4;
};

class StageEntry {
public:
    char pad0[4];
    CCCreature* creature;   // +4
    int state;              // +8
    int unkC[3];            // +0xC
    int f18;                // +0x18
    int f1c;
    int f20;                // +0x20
    int index;              // +0x24
    void RefreshTint();
};

namespace SmartData {
class Attribute {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08();
    virtual void vf24();
    int pad[6];
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class GameModePartyPicker {
public:
    char pad0[0xa2];
    short chosenCount;      // +0xA2
    char pad1[0xd8 - 0xa4];
    double lastSoundTime;   // +0xD8
    char pad2[0x124 - 0xe0];
    SmartData::Attribute selectedPartyMember;  // +0x124
    static float s_selectSoundCooldownSeconds;
    void DeselectEntry(StageEntry* entry);
};

// FUNCTION: 0x007661B0
void GameModePartyPicker::DeselectEntry(StageEntry* entry)
{
    if (chosenCount > 0 && entry != 0 && entry->state == 1) {
        entry->state = 2;
        entry->creature->vfB0(entry->f18, 1.0f, -2.0f, 1);
        EclipseGame* game = EclipseGame::Get();
        double t = game->unkB4->vf14();
        if (t - lastSoundTime > s_selectSoundCooldownSeconds) {
            lastSoundTime = t;
            entry->creature->PlaySoundSet(entry->f20, 1.0f, 0);
        }
        if (entry->index >= 0 && entry->index < 4) {
            SmartData::Attribute* attr = &selectedPartyMember;
            *(int*)((ECBase::ECDynArray<unsigned int>*)((Stub*)attr)->GetAddress_0xC())->At(entry->index) = -1;
            attr->vf24();
        }
        entry->index = -1;
        chosenCount = chosenCount - 1;
        entry->RefreshTint();
    }
}
