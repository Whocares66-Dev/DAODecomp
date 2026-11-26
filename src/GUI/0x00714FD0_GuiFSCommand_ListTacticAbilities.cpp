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

// FUNCTION: 0x00714FD0
void GuiFSCommand::ListTacticAbilities(GuiMovie* movie, const char* text)
{
    WideStringStream stream;
    stream << text;

    unsigned creature = 0xffffffff;
    stream.stream >> creature;
    int target = ReadInt(stream);
    int conditionBase = 0;
    stream.stream >> conditionBase;

    ECBase::ECDynArray<unsigned int> abilities(0);
    PartyTactics::ListAbilities(creature, target, conditionBase, &abilities);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0,
                                            abilities.GetData(), abilities.size(), GFxMovie::SV_Sticky);
}
