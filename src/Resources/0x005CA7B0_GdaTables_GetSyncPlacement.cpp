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
    virtual bool GetFloatByRowId(unsigned int row, unsigned int column, float* out);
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
    static bool __cdecl GetSyncPlacement(int table, int row, float* percentage, float* angleAttack, float* angleTarget, float* distance);
};

// FUNCTION: 0x005CA7B0
bool __cdecl GdaTables::GetSyncPlacement(int table, int row, float* percentage, float* angleAttack, float* angleTarget, float* distance)
{
    bool ok = false;
    float v;
    CRules* rules = g_rules;
    GdaStore* store = rules->gdaStore;
    C2DASource* t = store->FindTable(table);
    if (t != 0) {
        ok = t->GetFloatByRowId(row, 0x414a699c, &v);
        if (ok) {
            if (v > 0.0f) {
                *percentage = v;
                t->GetFloatByRowId(row, 0x92321b14, angleAttack);
                t->GetFloatByRowId(row, 0x85ffd766, angleTarget);
                t->GetFloatByRowId(row, 0x909085da, distance);
            } else {
                ok = false;
            }
        } else {
            ok = false;
        }
    }
    return ok;
}
