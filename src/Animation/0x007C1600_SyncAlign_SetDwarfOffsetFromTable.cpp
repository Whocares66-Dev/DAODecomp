// Candidate for 0x007C1600 SyncAlign::SetDwarfOffsetFromTable. Check: python tools/daocheck.py <this file>

class CCCreature;
class CObj7B0;

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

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
    virtual bool GetFloatByRowId(int rowId, unsigned int key, float* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    int pad0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

class CObj7B0 {
public:
    char pad0[0x58];
    short kind;
};

class CCCreature {
public:
    char pad0[0x7b0];
    CObj7B0* unk7B0;
};

class SyncAlign {
public:
    void SetDwarfOffset(float value);
    void SetDwarfOffsetFromTable(unsigned int tableId, int rowId, unsigned int creatureId);

    int partnerId;
    int followerId;
    CCCreature* owner;
    void* record;
};

// FUNCTION: 0x007C1600
void SyncAlign::SetDwarfOffsetFromTable(unsigned int tableId, int rowId, unsigned int creatureId)
{
    CCCreature* creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0) {
        GdaStore* store = g_rules->gdaStore;
        CObj7B0* obj = creature->unk7B0;
        C2DASource* table = store->FindTable(tableId);
        if (table != 0 && obj != 0 && obj->kind == 3) {
            float value = 1.0f;
            if (table->GetFloatByRowId(rowId, 0xe639a8c5, &value) && value > 9.999999974752427e-07f) {
                SetDwarfOffset(value);
            }
        }
    }
}
