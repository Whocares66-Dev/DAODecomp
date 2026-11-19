// Candidate for 0x006A9140 CCCreature::GetDeathblowAttackAnimationId.

class Stub {
public:
    void* GetVectorCopy_0x1C(void* out);
};

class NameRegistry {
public:
    class Entry40 {
    public:
        int pad0[15];
        ~Entry40();
    };
};

class CCCombatData {
public:
    static int s_weaponSetWS;
    static int s_weaponSetOW;
    static int s_weaponSetTW;
    static int s_weaponSetDW;
};

int CCCombatData::s_weaponSetWS;
int CCCombatData::s_weaponSetOW;
int CCCombatData::s_weaponSetTW;
int CCCombatData::s_weaponSetDW;

class CCCreature {
public:
    char pad0[0xC60];
    CCCombatData* combatData;
    int GetDeathblowAttackAnimationId();
};

// FUNCTION: 0x006A9140
int CCCreature::GetDeathblowAttackAnimationId()
{
    int iVar1 = 0;
    char buf[0x3C];
    ((Stub*)combatData)->GetVectorCopy_0x1C(buf);
    int v = *(int*)buf;
    int* local = (int*)buf;
    if (v == CCCombatData::s_weaponSetWS || v == CCCombatData::s_weaponSetOW)
    {
        iVar1 = 0x150;
    }
    else if (v == CCCombatData::s_weaponSetTW)
    {
        iVar1 = 0x151;
    }
    else if (v == CCCombatData::s_weaponSetDW)
    {
        iVar1 = 0x152;
    }
    ((NameRegistry::Entry40*)buf)->~Entry40();
    return iVar1;
}
