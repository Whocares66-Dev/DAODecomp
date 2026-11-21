namespace SmartData {
    class Attribute {
    public:
        int unk0[4];
        int Get();
    };
}

class C2DASource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void GetIntByRowId(unsigned int rowId, unsigned int colHash, int* out);
    virtual void GetBoolByRowId(int rowId, unsigned int colHash, unsigned char* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

__forceinline C2DASource* FindAbilityTable(GdaStore* s) { return s->FindTable(1); }
class CRules {
public:
    char pad0[4];
    GdaStore* gdaStore;
};
extern CRules* g_rules;

int GetAbilityType(unsigned int ability, int hint);

class CCCreature {
public:
    int GetLevel();
    float GetAttributeBase(unsigned int index);
};

class GuiAbilityRecords {
public:
    char pad0[0x168];
    SmartData::Attribute attr168;
    SmartData::Attribute attr178;
    SmartData::Attribute attr188;
    SmartData::Attribute attr198;
    char pad1[0x50];
    SmartData::Attribute attr1f8;
    static GuiAbilityRecords* Find(unsigned int id);
};

class CCCreatureStats {
public:
    char pad0[0x5c];
    CCCreature* creature;
    bool HasAbility(unsigned int ability, int abilityType);
    bool IsAbilityAvailable(unsigned int ability);
};

// FUNCTION: 0x0071BEF0
bool CCCreatureStats::IsAbilityAvailable(unsigned int ability) {
    GuiAbilityRecords* rec = GuiAbilityRecords::Find(ability);
    if (rec != 0) {
    int level = creature->GetLevel();
    bool levelOk = level >= rec->attr178.Get();
    bool bVar1 = rec->attr168.Get() == 0 || HasAbility(rec->attr168.Get(), 0);
    bool bVar2 = rec->attr188.Get() == 0 || (double)creature->GetAttributeBase(rec->attr188.Get()) >= (double)rec->attr198.Get();
    bool bVar3 = true;
    if (GetAbilityType(ability, 0) == 1) {
        unsigned int tableA = 1;
        C2DASource* t = FindAbilityTable(g_rules->gdaStore);
        int id = 0;
        t->GetIntByRowId(ability, 0xde32796d, &id);
        t = g_rules->gdaStore->FindTable(0x6f);
        unsigned char flag = 0;
        t->GetBoolByRowId(id, 0x9c01305e, &flag);
        if (flag != 0) {
            int iVar7 = 0;
            int i = 0;
            do {
                if (HasAbility(0x18707 - i, 0)) {
                    iVar7 = 4 - i;
                    break;
                }
                i = i + 1;
            } while (i < 4);
            bVar3 = rec->attr1f8.Get() <= iVar7;
        }
    }
    return levelOk && bVar1 && bVar2 && bVar3;
    }
    return false;
}



