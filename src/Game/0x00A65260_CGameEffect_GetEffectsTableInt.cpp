class C2DASource {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual int GetIntByRowId(int rowId, unsigned int columnHash, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

class CGameEffect {
public:
    virtual ~CGameEffect();
    int pad0[7];
    int id;
    int effectType;
    int GetEffectsTableInt(unsigned int columnHash, int defaultValue);
};

// FUNCTION: 0x00A65260
int CGameEffect::GetEffectsTableInt(unsigned int columnHash, int defaultValue)
{
    if (g_rules != 0) {
        C2DASource* table = g_rules->gdaStore->FindTable(0x88);
        if (table != 0) {
            table->GetIntByRowId(effectType, columnHash, &defaultValue);
        }
    }
    return defaultValue;
}
