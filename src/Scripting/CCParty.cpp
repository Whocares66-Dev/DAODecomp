#include "CCParty.h"
#include "CClientExoApp.h"
#include "CCCreature.h"

// FUNCTION: 0x0062FD10
CCArea* CCParty::GetControlledArea()
{
    if (!activePartyIds.empty()) {
        int id = g_clientExoApp == 0 ? -1 : g_clientExoApp->GetControlledCreatureId();
        CCCreature* creature = g_clientExoApp->GetCreatureById(id);
        if (creature != 0)
            return creature->Area();
    }
    return 0;
}
