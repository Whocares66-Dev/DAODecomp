class CCCreature;
class SyncAlign;

struct SyncPartnerInfo {
    CCCreature* owner;
};

class CCCreature {
public:
    char pad0[0x744];
    char pad744[0x0c];
    SyncPartnerInfo* info750;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class SyncAlign {
public:
    void SetRate(float rate);
    void StopPartnerRate();

    int partnerId;
    int followerId;
    CCCreature* owner;
    void* record;
};

// FUNCTION: 0x007C1EA0
void SyncAlign::StopPartnerRate()
{
    if (followerId != -1) {
        CCCreature* c = g_clientExoApp->GetCreatureById(followerId);
        if (c != 0) {
            SyncPartnerInfo* p = c->info750;
            if (p != 0 && p->owner == owner) {
                ((SyncAlign*)&c->pad744)->SetRate(0.0f);
            }
        }
    }
}
