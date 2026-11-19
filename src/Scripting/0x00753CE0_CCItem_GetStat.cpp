// Candidate for 0x00753CE0 CCItem::GetStat. Check: python tools/daocheck.py <this file>

class C2DASource {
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
    virtual void GetFloatByRowId(int rowId, unsigned int columnHash, float* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

class CCItem {
public:
    unsigned int GetStatColumnHash(int statId);
    int GetMaterialTypeMaterial();
    float GetStat(int statId);
    char pad0[0x464];
    unsigned short baseItem;
};

// FUNCTION: 0x00753CE0
float CCItem::GetStat(int statId)
{
    unsigned int columnHash = GetStatColumnHash(statId);
    float value = 0.0f;
    C2DASource* table = g_rules->gdaStore->FindTable(0x6e);
    if (table != 0) {
        table->GetFloatByRowId(baseItem, columnHash, &value);
    }
    float mult = 1.0f;
    int rowId = GetMaterialTypeMaterial();
    if (rowId != 0) {
        table = g_rules->gdaStore->FindTable(0x9f);
        if (table != 0) {
            table->GetFloatByRowId(rowId, columnHash, &mult);
        }
    }
    if (mult <= 0.0f) {
        mult = 1.0f;
    }
    return mult * value;
}
