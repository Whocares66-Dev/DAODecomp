#include "GUI/TournamentScoreboardEntry.h"

// FUNCTION: 0x0072B750
GUI::TournamentScoreboardEntry::TournamentScoreboardEntry()
    : field58(ECBase::ECString()), field80(false), field90(false)
{
    AddNamedMember(L"Name", &field58);
    AddNamedMember(L"Defeated", &field80);
    AddNamedMember(L"IsPlayer", &field90);
}
