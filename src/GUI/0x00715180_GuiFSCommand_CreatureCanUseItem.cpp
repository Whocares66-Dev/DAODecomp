#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "WideStringStream.h"
#include "CClientExoApp.h"
#include "gfx/GFxPlayer.h"
#include "CCCreature.h"

// FUNCTION: 0x00715180
void GuiFSCommand::CreatureCanUseItem(GuiMovie* movie, const char* name)
{
    ECBase::ECString fallback(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int cid = 0xffffffff;
    ss.stream >> cid;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    CCItem* item = g_clientExoApp->GetItemById(cid);
    if (creature != 0 && item != 0) {
        int canUse = creature->ForScript_CanUseItem(item);
        movie->SetFSCommandReturnValue(GFxValue((Double)canUse));
    }
}
