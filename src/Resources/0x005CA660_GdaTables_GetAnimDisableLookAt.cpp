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
    virtual void vf28();
    virtual bool GetBoolByRowId(unsigned int animId, unsigned int column, unsigned char* out);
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
    static unsigned char GetAnimDisableLookAt(unsigned int animId);
};

// FUNCTION: 0x005CA660
unsigned char GdaTables::GetAnimDisableLookAt(unsigned int animId)
{
    unsigned char flag = 0;
    if (animId > 0 && g_rules != 0) {
        C2DASource* t = g_rules->gdaStore->FindTable(0);
        if (t != 0) {
            t->GetBoolByRowId(animId, 0x7ef3cc0, &flag);
        }
    }
    return flag;
}
