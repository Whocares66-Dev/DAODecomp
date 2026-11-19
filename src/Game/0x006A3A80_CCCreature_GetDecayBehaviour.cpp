// Candidate for 0x006A3A80 CCCreature::GetDecayBehaviour.

class C2DASource {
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
    virtual void GetIntByRowId(unsigned int rowId, unsigned int columnId, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;  // +0x4
};

extern CRules* g_rules;

class CAppearance {
public:
    int pad0[0x58 / 4];
    unsigned short appearanceType;  // 0x58
};

class CCCreature {
public:
    int pad0[0x7B0 / 4];
    CAppearance* appearance;  // 0x7B0
    int GetDecayBehaviour();
};

// FUNCTION: 0x006A3A80
int CCCreature::GetDecayBehaviour()
{
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    unsigned short row = appearance->appearanceType;
    int result;
    result = 0;
    table->GetIntByRowId(row, 0x98BFB469, &result);
    return result;
}
