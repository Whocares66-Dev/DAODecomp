// Candidate for 0x006AAC50 CCCreature::UpdateSelectionRing.

class CCCreature;
class CCCreatureStats;
class CCParty;
class CClientExoApp;

class Stub {
public:
    bool GetByte_0xC();
};

namespace SmartData { class Attribute {
public:
    int unk0;
    unsigned int Get();
}; }

class GameMode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual bool ReturnFalse();
};

class GameModeController {
public:
    char pad0[0x74];
    GameMode* currentModeObject;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

// The call supplies the party in ecx; the folded global helper ignores it.
int __fastcall ControlledCreatureId(CCParty* party);

class CCParty {
public:
    bool IsSelected(unsigned int id);
};

class CCCreatureStats {
public:
    bool HasAbility(unsigned int ability, int abilityType);
};

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual unsigned char IsActive();
};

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
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual int IsDead();

    SmartData::Attribute attr4;                  // 0x004
    char pad0[0x70 - 8];
    SEffectsHolder effects;           // 0x070
    char pad1[0x421 - 0x74];
    unsigned char deactivationPending;  // 0x421
    char pad2[0x42C - 0x422];
    unsigned char interactive;        // 0x42C
    char pad3[0x4E8 - 0x42D];
    SmartData::Attribute isHostile;              // 0x4E8
    char pad4[0x4F8 - 0x4EC];
    SmartData::Attribute isInParty;              // 0x4F8
    char pad5[0x624 - 0x4FC];
    SmartData::Attribute inCombatAttribute;      // 0x624
    char pad6[0x7C4 - 0x628];
    SmartData::Attribute stats;                  // 0x7C4
    char pad7[0xA10 - 0x7C8];
    unsigned char cursorTargeted;     // 0xA10
    char pad8[0xB80 - 0xA11];
    unsigned char seenByParty;        // 0xB80

    void UpdateSelectionRing(bool param_1);
    void SetSelectionVfx(int param_1, bool param_2);
};

// FUNCTION: 0x006AAC50
void CCCreature::UpdateSelectionRing(bool param_1)
{
    GameMode* mode = g_clientExoApp->gameModeController->currentModeObject;
    if (!mode->ReturnFalse())
    {
        SetSelectionVfx(0, false);
        return;
    }
    int zero = 0;
    volatile int value = zero;
    CCParty* party = g_clientExoApp->GetParty();
    unsigned char inParty = ((Stub*)&isInParty)->GetByte_0xC();
    unsigned char sel;
    if (inParty != 0 && party->IsSelected(attr4.Get()) != false)
        sel = 1;
    else
        sel = 0;
    bool hostile = ((Stub*)&isHostile)->GetByte_0xC();
    if (IsDead() != 1)
    {
        unsigned char active = effects.IsActive();
        if (active != 0 && deactivationPending == 0)
        {
            if (inParty)
            {
                value = (sel != 0) + 0x7535;
            }
            else
            {
                unsigned char bVar1 = 0;
                CClientExoApp* app = g_clientExoApp;
                CCCreature* cid = app->GetCreatureById(ControlledCreatureId(party));
                if (cid != 0)
                {
                    if (cid->stats.Get() != 0)
                    {
                        CCCreatureStats* st = (CCCreatureStats*)cid->stats.Get();
                        if (st->HasAbility(0x15, 0))
                            bVar1 = 1;
                    }
                }
                if (seenByParty == 0 || interactive == 0)
                {
                    value = 0;
                }
                else if (hostile)
                {
                    if (cursorTargeted)
                        value = (bVar1 ? 14 : 0) + 0x753c;
                    else
                        value = (bVar1 ? 14 : 0) + 0x753b;
                }
                else if (((Stub*)&inCombatAttribute)->GetByte_0xC())
                    value = 0x7532;
            }
        }
        else value = zero;
    }
    else value = zero;
    SetSelectionVfx(value, param_1);
}


