#include <GUI/ChampionshipScoreboardEntry.h>

// From
// src/GUI/0x0072C2D0_GUI_ChampionshipScoreboardEntry_ChampionshipScoreboardEntry.cpp
// FUNCTION: 0x0072C2D0
GUI::ChampionshipScoreboardEntry::ChampionshipScoreboardEntry()
    : field58(ECBase::ECString()), field80(false), field90(false)
{
    AddNamedMember(L"Name", &field58);
    AddNamedMember(L"Winner", &field80);
    AddNamedMember(L"IsPlayer", &field90);
}

// From
// src/GUI/0x0072C4E0_GUI_ChampionshipScoreboardEntry_ChampionshipScoreboardEntry.cpp
// FUNCTION: 0x0072C4E0 GUI::ChampionshipScoreboardEntry::~ChampionshipScoreboardEntry
void EmitChampionshipScoreboardEntryDestructor(GUI::ChampionshipScoreboardEntry *object)
{
    object->GUI::ChampionshipScoreboardEntry::~ChampionshipScoreboardEntry();
}
