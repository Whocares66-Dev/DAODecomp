class CCCreatureStats {
public:
    unsigned char HasActiveBlendTreeAbility();
};

class CCCombatData {
public:
    unsigned char WeaponsDrawn();
};

class CCParty {
public:
    bool FindMemberWithinRange2D(float* position, float rangeSquared, unsigned* outId);
};

class LookAt {
public:
    void Disable();
};

namespace SmartData {
template<class T> class Attribute {
public:
    int pad0[4];
    T Get();
};
}

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    void SetInteger(unsigned index, int value);
    void SetFlag(unsigned index, int value);
};

class ObjectTimer {
public:
    int pad0[2];
    int deltaMilliseconds;
};

class CCObject {
public:
    char pad0[0x120];
    float position[4];
    char pad130[0x2B0 - 0x130];
    volatile int aiLevel;
    int unk2B4;
    ObjectTimer* objectTimer;
    char pad2BC[0x440 - 0x2BC];

    int GetPlayingAnimation();
    int GetCurrentCommandType();
    int QueueNewCommand(int type, CDataArrays* data, int a3, int a4, int a5, int a6, unsigned char a7);
};

class CCCreature : public CCObject {
public:
    char pad440[0x7C4 - 0x440];
    SmartData::Attribute<CCCreatureStats*> stats;
    char pad7D4[0x7E0 - 0x7D4];
    int idleTwitchCountdown;
    char pad7E4[0xB29 - 0x7E4];
    volatile bool combatSpeed;
    char padB2A[0xC60 - 0xB2A];
    CCCombatData* combatData;

    static float s_partyRangeSquared;
    bool IsInCombat();
    CCParty* GetParty();
    bool RecheckWeaponsDrawn(bool a, bool b);
    int PickPauseTwitchAnimation();
    LookAt* GetLookAt();
    void ResetTwitchCountdown(int initial);
    void UpdateIdleTwitch();
};

// FUNCTION: 0x006AB6E0
void CCCreature::UpdateIdleTwitch()
{
    if (IsInCombat() || GetPlayingAnimation() != 1)
        return;

    int command = GetCurrentCommandType();
    CDataArrays* commandData = 0;
    unsigned memberId = -1;
    if (command != 0)
        return;

    int level = aiLevel;
    if (level < 2) {
        if (!GetParty())
            return;
        if (!GetParty()->FindMemberWithinRange2D(position, s_partyRangeSquared, &memberId))
            return;
    }

    int* countdown = &idleTwitchCountdown;
    int delta = objectTimer->deltaMilliseconds;
    *countdown -= delta;
    if (*countdown > 0)
        return;

    bool canTwitch = !stats.Get()->HasActiveBlendTreeAbility();
    if (canTwitch && !RecheckWeaponsDrawn(false, false) && !combatData->WeaponsDrawn()) {
        if (combatSpeed) {
            commandData = new CDataArrays();
            commandData->SetInteger(0, 0x6f);
            commandData->SetFlag(3, true);
            QueueNewCommand(0xe, commandData, 0, 0, 0, 0, 0);
        }

        int animation = PickPauseTwitchAnimation();
        if (animation) {
            CDataArrays* twitch = new CDataArrays();
            twitch->SetInteger(0, animation);
            twitch->SetInteger(5, 400);
            twitch->SetInteger(2, -1);
            twitch->SetFlag(4, true);
            twitch->SetFlag(7, true);
            QueueNewCommand(0xe, twitch, 0, 0, 0, 0, 0);

            LookAt* look = GetLookAt();
            if (look)
                look->Disable();
        }
    }
    ResetTwitchCountdown(0);
}
