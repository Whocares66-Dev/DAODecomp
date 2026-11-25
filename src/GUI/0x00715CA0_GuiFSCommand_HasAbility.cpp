#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "WideStringStream.h"
#include "CClientExoApp.h"
#include "gfx/GFxPlayer.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"

// FUNCTION: 0x00715CA0
void GuiFSCommand::HasAbility(GuiMovie* movie, const char* name)
{
    ECBase::ECString text(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int ability = 0;
    ss.stream >> ability;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        CCCreatureStats* stats = creature->stats.Get();
        if (stats != 0) {
            bool b = stats->HasAbility(ability, 0);
            int value = (int)b;
            movie->SetFSCommandReturnValue(GFxValue((Double)value));
        }
    }
}
