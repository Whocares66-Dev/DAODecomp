#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "WideStringStream.h"
#include "CClientExoApp.h"
#include "gfx/GFxPlayer.h"
#include "CCItem.h"

// FUNCTION: 0x007152F0
void GuiFSCommand::GetItemStat(GuiMovie* movie, const char* name)
{
    ECBase::ECString fallback(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int stat = 0;
    ss.stream >> stat;
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0) {
        movie->SetFSCommandReturnValue(GFxValue((Double)item->GetStat(stat)));
    }
}
