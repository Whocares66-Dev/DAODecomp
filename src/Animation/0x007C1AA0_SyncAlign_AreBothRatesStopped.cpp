class CCCreature;

struct SyncRecord {
    CCCreature* owner;
    int pad4[2];
    float rate;
};

class CCCreature {
public:
    char pad0[0x750];
    SyncRecord* syncRecord;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class SyncAlign {
public:
    int AreBothRatesStopped();

    int partnerId;
    int followerId;
    CCCreature* owner;
    SyncRecord* record;
};

// FUNCTION: 0x007C1AA0
int SyncAlign::AreBothRatesStopped()
{
    bool recordStopped = true;
    if (record != 0) {
        recordStopped = record->rate <= 9.999999974752427e-07f ? true : false;
    }
    bool partnerStopped = true;
    CCCreature* c = g_clientExoApp->GetCreatureById(followerId);
    if (c != 0) {
        SyncRecord* r = c->syncRecord;
        if (r != 0 && r->owner == owner) {
            partnerStopped = r->rate <= 9.999999974752427e-07f ? true : false;
        }
    }
    if (recordStopped && partnerStopped) {
        return true;
    }
    return false;
}
