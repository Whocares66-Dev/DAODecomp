#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x0065D1B0
int ScriptCommand::SET_MUSIC_VOLUME_STATE_BY_TAG(int, int)
{
    int state;
    ECBase::ECString tag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&state) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetControlledCreature();
    if (c != 0) {
        CCArea* area = c->GetArea();
        if (area != 0)
            area->SetMusicVolumeStateByTag(tag, state);
    }
    return 0;
}
