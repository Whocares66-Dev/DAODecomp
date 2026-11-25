#include <vector>
#include "ECBase/ECDynArray.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CCParty.h"
extern "C" void __cdecl _invalid_parameter_noinfo();






extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x006300B0
void CCParty::RemoveMembersAreaEntries()
{
    unsigned int count = activePartyIds.size();
    for (unsigned int i = 0; i < count; ++i) {
        CCCreature* c = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (c != 0) {
            c->ReleaseAreaSlot();
        }
    }
}
