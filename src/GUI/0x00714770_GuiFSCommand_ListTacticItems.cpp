#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "PartyTactics.h"
#include "ECBase/ECDynArray.h"
#include "gfx/GFxPlayer.h"
#include <stdlib.h>

// FUNCTION: 0x00714770
void GuiFSCommand::ListTacticItems(GuiMovie* param_1, char* param_2)
{
    ECBase::ECDynArray<unsigned int> items(0);
    int target = atoi(param_2);
    PartyTactics::ListItems(target, &items);
    param_1->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, items.GetData(), items.size(), GFxMovie::SV_Sticky);
}
