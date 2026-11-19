namespace NameRegistry {
class Entry40 {
public:
    int unk0;
    ~Entry40();
};
}

class CombatTreeSetRecord : public NameRegistry::Entry40 {
public:
    CombatTreeSetRecord();
};

class Buf28 {
public:
    Buf28() {}
    char pad[0x1c];
};

class ScriptBackend {
public:
    bool ForScript_IsHumanoid();
};

class CCCombatData {
public:
    void ChooseWeaponSetRecord(void* outRecord, void* equipment);
    NameRegistry::Entry40 GetVectorCopy_0x1C();
    void SetWeaponSetRecord(void* record);
};

class CCCreature {
public:
    char pad0[0xBE0];
    int equipment[4];              // 0xBE0
    char pad1[0xC60 - 0xBF0];
    CCCombatData* combatData;      // 0xC60
    void ApplyAnimationTree(int kind, void* name, int flag);
    void RefreshWeaponStyleTrees();
};

struct Scratch {
    Buf28 a;
    Buf28 b;
    NameRegistry::Entry40 cur;
    Buf28 c;
    Buf28 d;
};

// FUNCTION: 0x006B8D40
void CCCreature::RefreshWeaponStyleTrees()
{
    if (((ScriptBackend*)this)->ForScript_IsHumanoid())
    {
        CombatTreeSetRecord rec;
        int state = 0;
        combatData->ChooseWeaponSetRecord(&rec, equipment);
        Scratch s = { Buf28(), Buf28(), combatData->GetVectorCopy_0x1C(), Buf28(), Buf28() };
        if (rec.unk0 != s.cur.unk0)
        {
            combatData->SetWeaponSetRecord(&rec);
            ApplyAnimationTree(2, &s.c, 0);
            ApplyAnimationTree(2, &s.d, 0);
            ApplyAnimationTree(0, &s.a, 0);
            ApplyAnimationTree(0, &s.b, 0);
        }
    }
}
