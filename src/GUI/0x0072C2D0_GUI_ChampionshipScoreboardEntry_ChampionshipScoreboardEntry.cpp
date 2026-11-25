#include "GUI/ChampionshipScoreboardEntry.h"

// FUNCTION: 0x0072C2D0
GUI::ChampionshipScoreboardEntry::ChampionshipScoreboardEntry()
    : field58(ECBase::ECString()), field80(false), field90(false)
{
    AddNamedMember(L"Name", &field58);
    AddNamedMember(L"Winner", &field80);
    AddNamedMember(L"IsPlayer", &field90);
}
