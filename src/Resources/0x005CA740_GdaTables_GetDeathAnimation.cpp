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
    virtual bool GetIntByRowId(unsigned int row, unsigned int column, int* out);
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

class GdaTables {
public:
    static int __cdecl GetDeathAnimation(unsigned int row, int unsync, int castColumn);
};

// FUNCTION: 0x005CA740
int __cdecl GdaTables::GetDeathAnimation(unsigned int row, int unsync, int castColumn)
{
    int result = 0;
    if (g_rules == 0) {
        return 0;
    }
    GdaStore* store = g_rules->gdaStore;
    C2DASource* t = store->FindTable(((char)unsync != 0) + 0x66);
    if (t != 0) {
        unsigned int mask = ((unsigned char)castColumn != 0) ? 0xffffffffu : 0u;
        t->GetIntByRowId(row, (mask & 0xd0fe5e09) + 0x2855abec, &result);
    }
    if (result == 0) {
        result = 0xfa;
    }
    return result;
}
