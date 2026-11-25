#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "WideStringStream.h"
#include "CClientExoApp.h"
#include "gfx/GFxPlayer.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"

// FUNCTION: 0x00716250
void GuiFSCommand::IsModalAbilityActive(GuiMovie* movie, const char* name) {
    ECBase::ECString key(name);
    WideStringStream ss;
    ss << name;
    unsigned id = 0xffffffff;
    ss.stream >> id;
    unsigned cc = 0;
    ss.stream >> cc;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature) {
        CCCreatureStats* stats = creature->stats.Get();
        unsigned value = cc;
        value = stats->activeModalAbilities.VectorContains(value);
        movie->SetFSCommandReturnValue(GFxValue((Double)(int)value));
    } else {
        GFxValue v;
        v.SetBoolean(false);
        movie->SetFSCommandReturnValue(v);
    }
}
