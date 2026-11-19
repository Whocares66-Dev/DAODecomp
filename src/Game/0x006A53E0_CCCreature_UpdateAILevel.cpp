namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int unk0;
};
}

namespace AI {
int __cdecl AdjustAILevelForBand(void* creature, int baseLevel);
}

class CCCombatData {
public:
    int combatState;
};

class CCParty {
public:
    int IsInParty(unsigned int id);
};

class ScriptBackend {
public:
    void ForScript_SetAILevel(void* obj, int level);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    ScriptBackend* aiMaster;
    CCParty* GetParty();
    int GetControlledCreatureId();
    unsigned int GetControlledCreatureAreaId();
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void UpdateAILevel();

    SmartData::Attribute attr;         // 0x004
    int pad0[(0x254 - 8) / 4];
    unsigned int areaId;               // 0x254
    int pad1[(0xC60 - 0x258) / 4];
    CCCombatData* combatData;          // 0xC60
};

// FUNCTION: 0x006A53E0
void CCCreature::UpdateAILevel()
{
    int level = -1;
    unsigned int id = attr.Get();
    if ((unsigned int)g_clientExoApp->GetControlledCreatureId() == id)
    {
        level = 4;
    }
    else
    {
        if (combatData != 0 && combatData->combatState != 0)
        {
            level = AI::AdjustAILevelForBand(this, 2);
        }
        else
        {
            bool handled = false;
            if (g_clientExoApp->GetParty() != 0)
            {
                unsigned int id2 = attr.Get();
                if (g_clientExoApp->GetParty()->IsInParty(id2))
                {
                    level = 3;
                    handled = true;
                }
            }
            if (!handled)
            {
                unsigned int myArea = areaId;
                if (myArea == g_clientExoApp->GetControlledCreatureAreaId())
                    level = AI::AdjustAILevelForBand(this, 1);
            }
        }
    }
    g_clientExoApp->aiMaster->ForScript_SetAILevel(this, level);
}
