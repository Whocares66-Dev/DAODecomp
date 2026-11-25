#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "WideStringStream.h"
#include "GuiAbilityRecords.h"
#include "gfx/GFxPlayer.h"

// FUNCTION: 0x00715F70
void GuiFSCommand::FirstPrereqOf(GuiMovie* movie, const char* name)
{
    ECBase::ECString label(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0;
    ss.stream >> id;
    unsigned int root = GuiAbilityRecords::FindPrereqRoot(id, 0x14);
    Double d = (Double)root;
    GFxValue v(d);
    movie->SetFSCommandReturnValue(v);
}
