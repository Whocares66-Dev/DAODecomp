// Candidate for 0x006ABA40 CCCreature::EnterCombat.

class CDataArrays {
public:
    char pad0[0x20];
    CDataArrays();
    void SetInteger(int index, int value);
};

class CCCombatData {
public:
    unsigned char WeaponsDrawn();
};

class ScriptBackend {
public:

};

class CCObject : public ScriptBackend {
public:
    int GetCurrentCommandType();
    int QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7);
    bool IsAnimationActive(int id);
    void PlayOverlayAnimation(int id, unsigned char flag, float t);
};

class CCCreature : public CCObject {
public:
    char pad0[0xB20];
    int movementState;          // 0xB20
    char pad1[0xC60 - 0xB24];
    CCCombatData* combatData;   // 0xC60
    bool ForScript_IsHumanoid();
    void SetCombatTrees(int a);
    void EnterCombat();
};




int __cdecl rand();

// FUNCTION: 0x006ABA40
void CCCreature::EnterCombat()
{
    static int s_weaponDrawDelayMinMs = 0;
    static int s_weaponDrawDelayMaxMs = 0;
    if (ForScript_IsHumanoid())
    {
        if (!combatData->WeaponsDrawn())
        {
            if (GetCurrentCommandType() == 0)
            {
                int minMs = s_weaponDrawDelayMinMs;
                int delay = (minMs <= 0 ? 0 : -1) & minMs;
                int span = s_weaponDrawDelayMaxMs - minMs;
                if (span > 0)
                    delay += rand() % span;
                CDataArrays* arr = new CDataArrays();
                arr->SetInteger(0, 1);
                arr->SetInteger(1, delay);
                QueueNewCommand(0x27, (int)arr, 0, 0, 0, 0, 0);
            }
            else if (movementState != 0)
            {
                if (!IsAnimationActive(100))
                {
                    if (!IsAnimationActive(0x6d))
                        PlayOverlayAnimation(0x6c, 0, 3.0f);
                }
            }
        }
    }
    else
    {
        if (GetCurrentCommandType() == 0)
        {
            CDataArrays* arr = new CDataArrays();
            arr->SetInteger(0, 100);
            arr->SetInteger(3, 1);
            QueueNewCommand(0xe, (int)arr, 1, 1, 0, -1, 1);
            return;
        }
    }
    SetCombatTrees(1);
}


