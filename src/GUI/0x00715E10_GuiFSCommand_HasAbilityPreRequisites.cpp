#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "WideStringStream.h"
#include "CClientExoApp.h"
#include "gfx/GFxPlayer.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"

// FUNCTION: 0x00715E10
void GuiFSCommand::HasAbilityPreRequisites(GuiMovie* movie, const char* name)
{
    ECBase::ECString label(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int level = 0;
    ss.stream >> level;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature) {
        CCCreatureStats* stats = creature->stats.Get();
        if (stats) {
            GFxValue ret;
            ret.SetBoolean(stats->IsAbilityAvailable(level));
            movie->SetFSCommandReturnValue(ret);
        }
    }
}
