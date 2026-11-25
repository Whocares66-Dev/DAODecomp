#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "WideStringStream.h"
#include "PartyTactics.h"
#include "ECBase/ECDynArray.h"
#include "gfx/GFxPlayer.h"

__forceinline int ReadInt(WideStringStream& stream) {
    int value = 0;
    stream.stream >> value;
    return value;
}

// FUNCTION: 0x00714E20
void GuiFSCommand::ListTacticActions(GuiMovie* movie, const char* text)
{
    WideStringStream stream;
    stream << text;

    unsigned creature = 0xffffffff;
    stream.stream >> creature;
    int target = ReadInt(stream);
    int conditionBase = 0;
    stream.stream >> conditionBase;

    ECBase::ECDynArray<unsigned int> actions(0);
    PartyTactics::ListCommands(creature, target, conditionBase, &actions);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0,
                                            actions.GetData(), actions.size(), GFxMovie::SV_Sticky);
}
