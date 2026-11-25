// Candidate for 0x006985A0 CCObject::RaiseProjectileLaunched.

class CClientExoApp {
public:
    void* GetProjectileById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

struct ProjectileObj {
    int pad0[0x112];
    int unk448;
    char pad1[0x6E];
    unsigned char unk4BA;
};

#include "CCObject.h"

// FUNCTION: 0x006985A0
unsigned char CCObject::RaiseProjectileLaunched(void* eventRecord)
{
    CCObject* q = (CCObject*)GetProjectileQueue();
    unsigned int id = q->ListPopFront();
    ProjectileObj* p = (ProjectileObj*)g_clientExoApp->GetProjectileById(id);
    if (p != 0) {
        p->unk448 = 2;
        if (p->unk4BA != 0) {
            ConsumeAmmunition();
        }
    }
    return 1;
}
