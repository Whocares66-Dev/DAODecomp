// Candidate for 0x00A2CD70 CRules::GetGlobalFloat.

class C2DASource {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void GetFloatByRowId(unsigned int row, unsigned int columnHash, float* value);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
    static float GetGlobalFloat(unsigned int row, unsigned int columnHash, float defaultValue);
};

extern CRules* g_rules;

// FUNCTION: 0x00A2CD70
float CRules::GetGlobalFloat(unsigned int row, unsigned int columnHash, float defaultValue)
{
    C2DASource* table = g_rules->gdaStore->FindTable(0x69);
    if (table) {
        table->GetFloatByRowId(row, columnHash, &defaultValue);
    }
    return defaultValue;
}
