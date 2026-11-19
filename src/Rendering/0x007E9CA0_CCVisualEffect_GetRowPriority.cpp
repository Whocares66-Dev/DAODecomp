// Candidate for 0x007E9CA0 CCVisualEffect::GetRowPriority.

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
    virtual void vf24();
    virtual void GetIntByRowId(unsigned int rowId, unsigned int columnHash, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    int pad0;
    GdaStore* gdaStore; // +0x4
};

extern CRules* g_rules;

class CCVisualEffect {
public:
    static int GetRowPriority(unsigned int rowId);
};

// FUNCTION: 0x007E9CA0
int CCVisualEffect::GetRowPriority(unsigned int rowId)  
{
    int result = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(8);
    if (table != 0) {
        table->GetIntByRowId(rowId, 0x76e5bbcb, &result);
    }
    return result;
}
