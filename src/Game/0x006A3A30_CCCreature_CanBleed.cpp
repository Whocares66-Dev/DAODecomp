// Candidate for 0x006A3A30 CCCreature::CanBleed.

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
    virtual int GetIntByRowId(unsigned int rowId, unsigned int column, int* out);  // slot 10 (+0x28)
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0[1];
    GdaStore* gdaStore;  // +0x4
};

extern CRules* g_rules;

class CAppearance {
public:
    int pad0[0x58 / 4];
    unsigned short appearanceType;  // +0x58
};

class CCCreature {
public:
    int pad0[0x7B0 / 4];
    CAppearance* appearance;  // +0x7B0
    bool CanBleed();
};

// FUNCTION: 0x006A3A30
bool CCCreature::CanBleed()
{
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    unsigned short type = appearance->appearanceType;
    int value = 1;
    table->GetIntByRowId(type, 0x423ad260, &value);
    return value != 0;
}
