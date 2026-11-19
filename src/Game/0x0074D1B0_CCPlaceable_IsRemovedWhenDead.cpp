class C2DASource;

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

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
    virtual void GetIntByRowId(unsigned short rowId, unsigned int key, int* out);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

class CCPlaceable {
public:
    int pad0[0x4F0 / 4];
    unsigned short appearance;
    bool IsRemovedWhenDead();
};

// FUNCTION: 0x0074D1B0
bool CCPlaceable::IsRemovedWhenDead()
{
    C2DASource* table = g_rules->gdaStore->FindTable(0x5d);
    bool result = false;
    if (table != 0) {
        int out = 0;
        table->GetIntByRowId(appearance, 0x1deaa1ea, &out);
        result = out != 0;
    }
    return result;
}
