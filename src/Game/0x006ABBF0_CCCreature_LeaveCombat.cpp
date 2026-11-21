extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Candidate for 0x006ABBF0 CCCreature::LeaveCombat.

class CCCombatData {
public:
    char pad0[4];
    int attackTargetId;          // 0x04
    unsigned char pad1[2];
    unsigned char templateWeaponsDrawn;   // 0x0A
    unsigned char WeaponsDrawn();
};

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    void SetInteger(int index, int value);
};

class CCObject {
public:
    bool IsAnimationActive(int row);
    void PlayOverlayAnimation(int animId, unsigned char force, float blend);
    int GetCurrentCommandType();
    int QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7);
};

class ScriptBackend {
public:
    bool ForScript_IsHumanoid();
};

class CCCreature {
public:
    char pad0[0xB20];
    int movementState;           // 0xB20
    char pad1[0xC60 - 0xB24];
    CCCombatData* combatData;    // 0xC60
    bool ForScript_IsHumanoid();
    void SetCombatTrees(int a);
    void LeaveCombat();
};

int rand();
void* operator_new(unsigned int size);

// FUNCTION: 0x006ABBF0
void CCCreature::LeaveCombat()
{
    static int s_weaponSheatheDelayMinMs;
    static int s_weaponSheatheDelayMaxMs;

    combatData->attackTargetId = -1;
    bool humanoid = ForScript_IsHumanoid();
    if (humanoid) {
        CCCombatData* cd = combatData;
        unsigned char flag = cd->templateWeaponsDrawn;
        _ReadWriteBarrier();
        if (flag)
            return;
        if (cd->WeaponsDrawn() == 1)
        {
            if (movementState != 0)
            {
                if (!((CCObject*)this)->IsAnimationActive(0x65))
                {
                    if (!((CCObject*)this)->IsAnimationActive(0x6c))
                    {
                        ((CCObject*)this)->PlayOverlayAnimation(0x6d, 0, 3.0f);
                        return;
                    }
                }
                return;
            }
            else
            {
                int minMs = s_weaponSheatheDelayMinMs;
                int delay = ((minMs <= 0) - 1) & minMs;
                int range = s_weaponSheatheDelayMaxMs - minMs;
                if (range > 0)
                    delay += rand() % range;
                CDataArrays* arr = new CDataArrays();
                arr->SetInteger(0, 0);
                arr->SetInteger(1, delay);
                ((CCObject*)this)->QueueNewCommand(0x27, (int)arr, 0, 0, 0, 0, 0);
                return;
            }
        }
    } else {
        if (((CCObject*)this)->GetCurrentCommandType() == 0)
        {
            CDataArrays* arr = new CDataArrays();
            arr->SetInteger(0, 0x65);
            arr->SetInteger(3, 1);
            ((CCObject*)this)->QueueNewCommand(0xe, (int)arr, 1, 1, 0, -1, 1);
            return;
        }
    }
    SetCombatTrees(0);
}

