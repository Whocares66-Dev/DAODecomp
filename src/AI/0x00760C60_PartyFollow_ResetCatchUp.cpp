#include "PartyFollow.h"
#include "CCParty.h"
#include "CCCreature.h"
#include "CClientExoApp.h"

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00760C60
void __stdcall PartyFollow::ResetCatchUp(CCParty* party)
{
    ECBase::ECDynArray<unsigned int> a(0);
    a = party->activePartyIds;
    ECBase::ECDynArray<unsigned int> b(0);
    b = party->nonPartyFollowerIds;

    unsigned n = a.size();
    unsigned total = n + b.size();
    for (unsigned i = 0; i < total; ++i) {
        CCCreature* c;
        if (i < n) c = g_clientExoApp->GetCreatureById(a[i]);
        else c = g_clientExoApp->GetCreatureById(b[i-n]);
        if (c) c->movementController.speedOffset = 0.0f;
    }
}
