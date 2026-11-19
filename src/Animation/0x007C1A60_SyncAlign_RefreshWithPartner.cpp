class CCCreature;
class CClientExoApp;

class SyncAlign {
public:
    void UpdateRecord();
    void RefreshWithPartner();

    static float s_dwarfOffset;

    int partnerId;
    int followerId;
    CCCreature* owner;
    void* record;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    char pad0[0x744];
    char pad1[0xc];
    int* ptr750;
};

// FUNCTION: 0x007C1A60
void SyncAlign::RefreshWithPartner()
{
    if (followerId != -1) {
        CCCreature* c = g_clientExoApp->GetCreatureById(followerId);
        if (c != 0 && c->ptr750 != 0 && *c->ptr750 == (int)owner) {
            ((SyncAlign*)(c->pad0 + 0x744))->UpdateRecord();
        }
    }
    UpdateRecord();
}
